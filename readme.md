# Redis-based Fixed Window Rate Limiter (C++)

A basic fixed-window rate limiter implemented in C++ using Redis as a distributed counter store.  
This project demonstrates how Redis can be used to enforce request limits per IP + route.

---

## Features

- Fixed window rate limiting
- Per `IP + route` keying
- Redis-backed counter with TTL
- Implemented in C++ using `hiredis`
- Simple, readable, and beginner-friendly

---

## How It Works (Fixed Window)

For each request:
1. A Redis key is generated as:
    <ipAddress><route>

2. If the key exists:
- Read the current count
- If `count >= max_allowed_requests` → block request
- Else → increment the counter

3. If the key does not exist:
- Create the key with value `1`
- Set TTL (`EXPIRE`) to define the window size

After TTL expires, Redis automatically deletes the key, starting a new window.

---

## Tech Stack

- **Language:** C++
- **Redis Client:** hiredis
- **Database:** Redis
- **Environment:** WSL (Ubuntu)
- **Build Tool:** g++

---

## Prerequisites

Make sure Redis and hiredis are installed:

```bash
sudo apt update
sudo apt install -y redis-server libhiredis-dev g++
sudo service redis-server start
redis-cli ping
# PONG
```

---

## Build & Run

- **Compile** : g++ rate_limiter.cpp -lhiredis -o rate_limiter
- **Run** : ./rate_limiter

