from OpenSSL import crypto


if __name__ == "__main__":
    aia_ext = crypto.X509Extension(
        b"authorityInfoAccess", False,
        b"OCSP;URI:http://ocsp.example.com/,caIssuers;"
        b"URI:http://myca.example.com/ca.cer")
    print(f"Ext is: {aia_ext}")
