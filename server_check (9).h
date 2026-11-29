#!/bin/bash

echo "================================"
echo "Daytime Server Health Check"
echo "================================"

echo "Connecting to Daytime Server..."

../daytimeclient2.exe 127.0.0.1 1313

echo "================================"
echo "Health check completed."
echo "================================"