#include <iostream>
#include <stdlib.h>
#include <yaml-cpp/yaml.h>

void usage(char *progname) {
    std::cerr << "Usage: " << progname << " <config.yml>" << std::endl;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        usage(argv[0]);
        return(EXIT_FAILURE);
    }

    YAML::Node config;

    try {
        config = YAML::LoadFile(argv[1]);
    } catch (YAML::Exception e) {
        std::cerr << "Couldn't load config file: " << e.what()
                  << std::endl;
        return(EXIT_FAILURE);
    }

    std::cout << "Config loaded successfully! You want to generate "
              << config["num_certs"] << " certificates." << std::endl;
    
    return(EXIT_SUCCESS);
}
