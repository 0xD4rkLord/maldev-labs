# maldev-labs

Windows C++ / WinAPI learning labs. For educational purposes!

## Labs

- [01 - Local Shellcode Loader](01-shellcode-loader/)  
  Local execution with `VirtualAlloc`, `memcpy`, `VirtualProtect`, and `CreateThread`.

- [02 - XOR Payload Loader](02-xor-payload-loader/)  
  Offline XOR encryption and runtime decryption of Notepad payload.

- [03 - Base64 Encoder and Decoder](03-base64-tool/)  
  Base64 encoding and decoding with the Windows Crypt32 API.

- [04 - PE Reader](04-pe-reader/)
  Reads PE headers and section information.

- [05 - DLL Loader](05-DLL-loader/) 
  Loads a DLL and calls a function through `GetProcAddress`.

  - [06 - HTTP Dropper](06-http-dropper/)
  Downloads an XOR-encrypted payload over HTTP and executes it in memory.