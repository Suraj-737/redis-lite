# redis-lite

A lightweight, Redis-inspired **in-memory key-value cache** written in C++. It implements **LRU (Least Recently Used) eviction**, **TTL (Time-To-Live) expiry** per key, and simple **file-based persistence**, all driven through a minimal command-line interface similar to `redis-cli`.

## Features

- **O(1) get/put operations** using a hash map + doubly linked list.
- **TTL expiry** — each key can be stored with a custom time-to-live (in seconds); expired entries are automatically evicted on access.
- **LRU eviction** — when the cache reaches capacity, the least recently used entry is removed to make room.
- **Persistence** — cache contents are written to `data.txt` and reloaded on startup, skipping any entries that have already expired.
- **Simple command-line interface** for interacting with the cache (`SET`, `GET`, `EXIT`).

## Project Structure

```
redis-lite/
├── .vscode/
│   └── tasks.json   # VS Code build task configuration
├── .gitignore
├── README.md
├── lru.h             # Class/struct declarations (Node, LRUCache) and function prototypes
├── lru.cpp           # Core LRU + TTL logic and file persistence implementation
├── main.cpp          # Command-line driver program (entry point)
└── data.txt          # Auto-generated persistence file (created at runtime, gitignored)
```

## How It Works

### Cache Structure
- Each cache entry is stored as a `Node` containing a `key`, `val`, `expiry` timestamp, and pointers to form a doubly linked list.
- An `unordered_map<int, Node*>` provides O(1) lookup from key to node.
- The linked list is ordered by recency: the head is the most recently used entry, and the tail is the least recently used.

### TTL Expiry
- Every entry stores an absolute `expiry` timestamp (`current time + ttl`), in seconds.
- On `get()`, if the current time has passed the entry's expiry, the entry is removed and `-1` is returned, just like a cache miss.

### Eviction Policy
- If the cache is full when a new key is inserted, the node at the tail (least recently used) is evicted before the new node is added.

### Persistence
- On every `put()`, the entire cache is serialized to `data.txt` as `key value expiry` per line.
- On startup, `loadFromFile()` reads `data.txt` and re-inserts only the entries that have **not yet expired**, recalculating their remaining TTL relative to the current time.

## Getting Started

### Clone the repository

```bash
git clone https://github.com/Suraj-737/redis-lite.git
cd redis-lite
```

### Build

Requires a C++11 (or later) compiler.

```bash
g++ -std=c++17 -o redis-lite main.cpp lru.cpp
```

> A VS Code build task is also included at `.vscode/tasks.json` — press `Ctrl+Shift+B` to build directly from the editor.

### Run

```bash
./redis-lite
```

The program reads commands from standard input until `EXIT` is entered.

## Usage / Commands

| Command | Syntax                | Description                                      |
|---------|-----------------------|---------------------------------------------------|
| `SET`   | `SET <key> <value> <ttl>` | Insert or update a key with a TTL (in seconds).   |
| `GET`   | `GET <key>`            | Retrieve a value; prints `-1` if missing/expired. |
| `EXIT`  | `EXIT`                 | Terminate the program.                            |

### Example Session

```
SET 1 100 60
SET 2 200 5
GET 1
100
GET 2
200
EXIT
```

If you wait more than 5 seconds before running `GET 2` again in a future session, it will return `-1` since the entry has expired.

## Known Limitations

- **Full-map rewrite on every `put`** — `saveToFile()` rewrites `data.txt` entirely on each insert/update, which is inefficient for large caches or high write throughput.
- **No thread safety** — the cache is not safe for concurrent access from multiple threads.
- **Integer-only keys/values** — the cache currently supports only `int` keys and values; generalizing to templates would allow broader use.
- **No `size()`/`peek()` utilities** — only `get`/`put` are exposed; introspection helpers could be added.
- **Second-level TTL granularity** — expiry uses `chrono::system_clock` seconds, so sub-second TTLs are not supported.

## Possible Improvements

- Template the cache (`LRUCache<K, V>`) for generic key/value types.
- Batch or debounce persistence writes instead of writing on every `put`.
- Add a background sweep/thread to proactively evict expired entries.
- Add unit tests covering eviction order, TTL expiry, and persistence round-trips.

## Author

**Suraj Kumar Chaudhary**
M.Tech, Computer Science & Engineering
Dr. B R Ambedkar National Institute of Technology (NIT), Jalandhar
GitHub: [@Suraj-737](https://github.com/Suraj-737)

## License

This project is licensed under the **MIT License**.

Copyright © 2026 Suraj Kumar Chaudhary