#!/bin/bash

# Server ki IP aur Port (agar aap ke chat server ka port alag hai to yahan change kar lein)
HOST="127.0.0.1"
PORT=8080

echo "========================================="
echo "Starting Crash & Stress Test on $HOST:$PORT"
echo "========================================="

# Test 1: Ek saath 50 clients bhej kar server ko overload/crash check karna
echo "[Test 1] Sending 50 rapid connections..."
for i in {1..50}
do
    (echo "Client_$i: Hello"; sleep 0.1) | nc -w 1 $HOST $PORT >/dev/null 2>&1 &
done
wait
echo "[Test 1] Done."

# Test 2: Bina kuch bheje achanak connection tod dena (Abrupt disconnect)
echo "[Test 2] Testing abrupt client disconnect..."
for i in {1..10}
do
    nc -w 1 $HOST $PORT </dev/null >/dev/null 2>&1 &
done
wait
echo "[Test 2] Done."

# Test 3: Ajeeb / invalid / khali data bhej kar server ka reaction check karna
echo "[Test 3] Sending malformed & garbage data..."
printf "\x00\xff\xfe\r\n\r\n" | nc -w 2 $HOST $PORT >/dev/null 2>&1
head -c 2048 /dev/urandom | nc -w 2 $HOST $PORT >/dev/null 2>&1
echo "[Test 3] Done."

echo "========================================="
echo "Test Complete! Check karein ke server abhi bhi chal raha hai ya crash ho gaya."
echo "========================================="