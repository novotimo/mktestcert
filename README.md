# mktestcert

This is a utility for quickly generating a full cert chain with
a single command, since the OpenSSL CLI tool needs a directory
structure and a config file.

## Usage:

```
./mktestcert --ncerts 3 --alg ecdsa --curve p256 --out certs/
```

## Why do this in C++?

I would have chosen Python, but simply using C++ is quicker than
getting familiar with pyOpenSSL
