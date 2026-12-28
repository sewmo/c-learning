# c-learning

Small programs I wrote while learning C.

**Created:** February 2026 or earlier  
**Last changed:** 12 May 2026

## About

| Folder | What it does | Runs on |
|---|---|---|
| `n-queens` | Finds every way to place n queens on an n by n board so that none attack each other, using backtracking | Linux, Windows |
| `weighted-mean` | Calculates a weighted average | Linux, Windows |
| `calculator` | Divides two whole numbers | Linux, Windows |
| `whois-lookup` | Asks ARIN's WHOIS server who owns an IP address, over a raw socket | Windows |
| `auto-clicker` | Clicks the left or right mouse button at a chosen interval, for a chosen time | Windows |

My larger C projects have their own repositories, such as [socket-chatroom](https://github.com/sewmo/socket-chatroom), [httpd](https://github.com/sewmo/httpd) and [pcap](https://github.com/sewmo/pcap).

## Tools and libraries

- GCC, or MinGW on Windows
- C standard library
- Winsock for `whois-lookup` and the Windows API for `auto-clicker`

## Building

```
cd n-queens
gcc main.c -o main
```

On Windows, `whois-lookup` also needs Winsock:

```
gcc whois.c -o whois.exe -lws2_32
```

## Usage

```
$ ./main
Nth queens: 8
```

An 8 by 8 board has 92 solutions.

## To do

- The other operations in `calculator`.
- Linux support in `whois-lookup`. The headers are already there.

## Known bugs

- `n-queens` prints an empty board after the last solution.
- `calculator` drops the decimals and crashes when dividing by 0.
- `whois-lookup` writes every part of a longer answer over the previous one.
- `auto-clicker` says it starts in 5 seconds, but waits 4.

## License

MIT, see [LICENSE](LICENSE).
