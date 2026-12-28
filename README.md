# Packet Analyzer

A C++17 command-line packet analyzer and offline deep packet inspection (DPI) engine. It reads PCAP captures, parses Ethernet/IPv4/TCP/UDP headers, identifies applications through plaintext HTTP Host and TLS SNI fields, tracks five-tuple flows, applies filtering rules, and writes a filtered PCAP.

> This implementation analyzes captured packets. It does not capture live interfaces, decrypt TLS, or provide a web service.

## Features

- PCAP and packet-header validation
- Ethernet, IPv4, TCP, and UDP parsing
- TLS ClientHello SNI extraction
- HTTP Host header extraction
- DNS and port-based protocol classification
- Five-tuple network-flow tracking
- IP, domain, and application blocking rules
- Forwarded/dropped packet reporting
- Application and detected-domain summaries
- Filtered PCAP output
- Single-threaded and multithreaded implementations

## Requirements

- C++17 compiler
- CMake 3.16 or newer
- Python 3, only for generating the sample PCAP

## Build

```bash
cmake -S . -B build
cmake --build build --config Release
```

Windows with MinGW:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --config Release
```

## Run

Display packet summaries:

```bash
./build/packet_analyzer test_dpi.pcap 20
```

Analyze and filter packets:

```bash
./build/dpi_simple test_dpi.pcap filtered_output.pcap
```

Block YouTube traffic:

```bash
./build/dpi_simple test_dpi.pcap filtered_output.pcap --block-app YouTube
```

Block a domain or source IP:

```bash
./build/dpi_simple test_dpi.pcap filtered_output.pcap --block-domain youtube.com
./build/dpi_simple test_dpi.pcap filtered_output.pcap --block-ip 192.168.1.100
```

Generate a sample PCAP:

```bash
python generate_test_pcap.py
```

## Executables

| Target | Description |
|---|---|
| `packet_analyzer` | Prints packet-by-packet protocol summaries |
| `dpi_simple` | Recommended primary CLI: classify and filter packets |
| `dpi_engine` | Multithreaded DPI implementation |
| `dpi_core` | Modular engine with connection and rule components |

## How It Works

```text
PCAP file
  -> read PCAP global/packet headers
  -> parse Ethernet and IPv4
  -> parse TCP or UDP and payload offset
  -> extract TLS SNI or HTTP Host
  -> classify application
  -> track the five-tuple flow
  -> apply IP/domain/application rules
  -> forward or drop packet
  -> write filtered PCAP and summary
```

The five-tuple is source IP, destination IP, source port, destination port, and protocol.

## Project Structure

```text
include/                  Public headers
src/                      Implementations and CLI entry points
test/                     Unit tests
test_dpi.pcap             Sample capture
generate_test_pcap.py     Sample capture generator
PROJECT_GUIDE.md          Personal project and interview guide
```

## Example Result

With the included 77-packet sample capture and `--block-app YouTube`, the primary CLI identifies `www.youtube.com` through TLS SNI, marks the matching packet as blocked, forwards the remaining packets, and writes `filtered_output.pcap`.

## Provenance and Changes

This project began from a public GitHub reference implementation. It should not be presented as entirely original work. It was studied and adapted with local documentation, build organization, filtering/reporting entry points, sample data, and repository cleanup.

Before public reuse or redistribution, verify the original repository's license and replace `LICENSE.md` with the applicable upstream license and copyright notice.

## Limitations

- Offline PCAP analysis only; no live interface capture
- Primarily IPv4 and Ethernet support
- No TLS payload decryption
- No real-time kernel or firewall integration
- Signature-based classification may be incomplete
- Automated test coverage is still limited

## License Status

See `LICENSE.md`. The original upstream license could not be verified in the available project files.
