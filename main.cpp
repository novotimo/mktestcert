/*
 * Main file of mktestcert.
 * Author: Timothy Copeland
 * Created: 24NOV2025
 */

#include "main.hpp"

#include <iostream>

#include <cxxopts.hpp>

void add_options(cxxopts::Options opts) {
    opts.add_options()
        ("h,help", "Show help message")
        ("n,ncerts", "Number of certificates",
         cxxopts::value<int>()->default_value("1"))
        ("a,algo", "Cryptosystem of certs to generate",
         cxxopts::value<Algo>()->default_value("rsa"))
        ("e,extra", "Extra algorithm opts (usually bitsize)",
         cxxopts::value<std::string>()->default_value("2048"))
        ("p,password", "Privkey password",
         cxxopts::value<std::string>()->default_value("test"))
        ("P,nopassword", "Disable privkey encryption")
        ("o,outdir", "Output directory",
         cxxopts::value<std::string>()->default_value("certs"))
        ;
}

std::istream& operator>>(std::istream& in, Algo& algo) {
    std::string token;
    in >> token;

    if (token == "rsa") algo = Algo::RSA;
    else if (token == "dsa") algo = Algo::DSA;
    else if (token == "eddsa") algo = Algo::EDDSA;
    else if (token == "ecdsa") algo = Algo::ECDSA;
    else if (token == "mlkem") algo = Algo::MLKEM;
    else
        throw cxxopts::exceptions::invalid_option_format(
            "Invalid algo: " + token);
    
    return in;
}

std::istream& operator>>(std::istream& in, EdCurve& curve) {
    std::string token;
    in >> token;

    if (token == "ed25519") curve = EdCurve::ED25519;
    else if (token == "ed448") curve = EdCurve::ED448;
    else
        throw cxxopts::exceptions::invalid_option_format(
            "Invalid Edwards curve: " + token);
    
    return in;
}

std::istream& operator>>(std::istream& in, MLKEMParamSet& params) {
    std::string token;
    in >> token;

    if (token == "512") params = MLKEMParamSet::MLKEM512;
    else if (token == "768") params = MLKEMParamSet::MLKEM768;
    else if (token == "1024") params = MLKEMParamSet::MLKEM1024;
    else
        throw cxxopts::exceptions::invalid_option_format(
            "Invalid MLKEM parameter set: " + token);
    
    return in;
}

Key gen_rsa_cert(RSAOpts& opts, const std::optional<Key>& issuer) {
    Key k;

    // Generate privkey
    EVP_PKEY_CTX *pkey_ctx = EVP_PKEY_CTX_new_from_name(NULL, "RSA", NULL);
    OSSL_PARAM params[RSA_MAXOPTS+1];
    
    EVP_PKEY_keygen_init(pkey_ctx);

    unsigned int i=0;
    if (opts.bits != std::nullopt)
        params[i++] = OSSL_PARAM_construct_uint("bits", &(*opts.bits));
    if (opts.primes != std::nullopt)
        params[i++] = OSSL_PARAM_construct_uint("primes", &(*opts.primes));
    if (opts.e != std::nullopt)
        params[i++] = OSSL_PARAM_construct_uint("e", &(*opts.e));
    params[i] = OSSL_PARAM_construct_end();
    EVP_PKEY_CTX_set_params(pkey_ctx, params);
    
    EVP_PKEY_generate(pkey_ctx, &k.priv_key);
    EVP_PKEY_CTX_free(pkey_ctx);

    // Generate cert
    

    return k;
}

void usage(cxxopts::Options opts) {
    std::cerr << opts.help() << std::endl;
}


int main(int argc, char *argv[]) {
    cxxopts::Options opts("mktestcert", "Generate a cert chain in one command");
    add_options(opts);

    
    
    return(0);
}
