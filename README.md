# mktestcert

This is a utility for quickly generating a full cert chain with
a single command, since the OpenSSL CLI tool needs a directory
structure and 10+ commands to generate a cert chain.

This is a bit simpler, generating everything from a YAML file
with sane defaults. The main use case is generating chains for testing
TLS-enabled software.

I've done this in C++ because PyOpenSSL doesn't often use bleeding-edge
versions of OpenSSL and doesn't implement the whole libcrypto API,
which I will need when we get an amendment the X509 supporting PQ
certs, as well as an OpenSSL implementation of them.


## Installation

```bash
mkdir build
cd build && cmake ..
cmake -B .
```

## Usage

```bash
./mktestcert.py <config.yml>
```

## Config files

The default config file is:

```yaml
default: []
```

## Planned features:
- [ ] Generate a self-signed certificate.
- [ ] Generate a chain with provided config.
- [ ] Generate a chain from default config with just the number
      of certs in the chain specified.
- [ ] Generate a chain with certain certificates provided
      (For obvious reasons this will only work if all of the
	  certificates from the root to certificate `n` is provided,
	  as well as the private key of certificate `n`).
- [ ] Ability to separately override the configuration of certain
      certs in the chain, such as changing just the RSA bit size
	  in the 3rd certificate in a 5-certificate chain.
- [ ] Support X509v3 extensions in a user-friendly way


## Debated features:
- Allowing users to provide a subset of key values from which to
  generate the rest, like generating an RSA key from `p` and `q`
  or and ED25519 key from its seed.
