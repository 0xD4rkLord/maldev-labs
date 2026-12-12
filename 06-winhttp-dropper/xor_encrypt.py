from pathlib import Path
import sys

if len(sys.argv) != 4:
    print("Usage: python3 xor_encrypt.py <input> <output> <hex_key>")
    raise SystemExit(1)

inputPath = Path(sys.argv[1])
outputPath = Path(sys.argv[2])
key = int(sys.argv[3], 16)

original = inputPath.read_bytes()
encrypted = bytes(byte ^ key for byte in original)
outputPath.write_bytes(encrypted)

print(f"Original size: {len(original)}")
print(f"Encrypted size: {len(encrypted)}")
print(f"XOR key: 0x{key:02X}")