import re

def xor_encode(shellcode_bytes, key):
    encoded_bytes = bytearray()
    for byte in shellcode_bytes:
        encoded_bytes.append(byte ^ key)
    return encoded_bytes

with open("shellcode.h", "r") as f:
    content = f.read()

# Extract hex bytes from the C-style array
hex_bytes_str = re.findall(r"\\x([0-9a-fA-F]{2})", content)
shellcode_bytes = bytearray([int(b, 16) for b in hex_bytes_str])

key = 0xDE
encoded_shellcode = xor_encode(shellcode_bytes, key)

# Format back to C-style array
c_array_format = "unsigned char buf[] = \n" + \
                 "\"" + \
                 "\"\n\"".join(["\\x{:02x}".format(b) for b in encoded_shellcode]) + \
                 "\";"

# Split into lines of 14 bytes for readability
formatted_lines = []
for i in range(0, len(encoded_shellcode), 14):
    chunk = encoded_shellcode[i:i+14]
    formatted_lines.append('"' + ''.join(['\\x{:02x}'.format(b) for b in chunk]) + '"')

c_array_format = 'unsigned char buf[] = \n' + '\n'.join(formatted_lines) + ';'

with open("encoded_shellcode.h", "w") as f:
    f.write(c_array_format)

print("Shellcode XOR encoded and saved to encoded_shellcode.h")


