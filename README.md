# maldev-labs

Windows C++ / WinAPI learning labs. Educational purposes!

## Labs

- [01 - Local Shellcode Loader](01-shellcode-loader/) — local shellcode execution with `VirtualAlloc`, `memcpy`, `VirtualProtect`, and `CreateThread`.
- [02 - XOR Payload Loader](02-xor-payload-loader/) — offline XOR encryption and runtime decryption of a Notepad payload.
- [03 - Base64 Encoder and Decoder](03-base64-tool/) — Base64 encoding and decoding with the Windows Crypt32 API.
- [04 - PE Reader](04-pe-reader/) — reads PE headers and section information.
- [05 - DLL Loader](05-DLL-loader/) — loads a DLL and calls a function through `GetProcAddress`.
- [06 - WinHTTP Dropper](06-winhttp-dropper/) — downloads an XOR-encrypted payload over HTTP and executes it in memory.
- [07 - Process Injection](07-process-injection/) — injects shellcode into a remote process and executes it with `CreateRemoteThread`.