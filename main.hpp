/*
 * Main header of mktestcert. Will mainly be a repository for types
 * to make main.cpp easier to read.
 * Author: Timothy Copeland
 * Created: 24NOV2025
 */

#include <string>
#include <optional>

#include <openssl/evp.h>


enum class Algo {
    RSA,
    DSA,
    EDDSA,
    ECDSA,
    MLKEM
};

enum class EdCurve {
    ED25519,
    ED448
};

enum class MLKEMParamSet {
    MLKEM512,
    MLKEM768,
    MLKEM1024
};

#define RSA_MAXOPTS 3
typedef struct RSAOpts {
    std::optional<unsigned int> bits;
    std::optional<unsigned int> primes;
    std::optional<unsigned int> e;
} RSAOpts;

#define DSA_MAXOPTS 2
typedef struct DSAOpts {
    std::optional<unsigned int> pbits;
    std::optional<unsigned int> qbits;
} DSAOpts;

typedef struct EDDSAOpts {
    EdCurve curve;
} EDDSAOpts;

typedef struct ECDSAOpts {
    // I won't make this into an enum, since OpenSSL has way too many curves
    std::string curve;
} ECDSAOpts;

typedef struct MLKEMOpts {
    
} MLKEMOpts;

typedef struct Key {
    EVP_PKEY *priv_key;
    X509 *cert;
} Key;
