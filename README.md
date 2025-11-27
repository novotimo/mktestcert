# mktestcert

This is a utility for quickly generating a full cert chain with
a single command, since the OpenSSL CLI tool needs a directory
structure and 10+ commands to generate a cert chain.

This is a bit simpler, generating everything from a yaml file
with sane defaults. The main use case is generating test chains for
TLS-enabled software.


## Prerequisites:

- pyopenssl
- PyYAML

It's recommended to run mktestcert in a virtualenv.

### Virtualenv setup

```bash
python -m venv venv
. ./venv/bin/activate
pip install -r requirements.txt
```

## Usage:

```
# Run the following line only if you're using a virtualenv:
. ./venv/bin/activate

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
