// Libraries import
#include <iostream>

// Headers import 
#include "integration_domain.h"

void show_help(){
    std::cout<<"First argument: dimensions"<<std::endline;
    std::cout<<"Second argument is domani shape:"<<std::endline;
    std::cout<<"Pick between s (hypersphere) r (hyperrectangol) p (poligon/polytot)"<<std::endline;
    std::cout<<"Then follow instructions of specified domain shape"<<std::endline;
}

int main(int argc; char* argv[]){
    printf("-----MonteCarlo integrator-----")
    if (argc == 0 || argc == 1){
        if (argv[0] == '-h'){
            show_help();
            return 0;
        }else{
            std::cerr<<"ERROR: 2 arguments must be given"<<std::endline<<"Run programm with argument '-h'"<<std::endline;
            return 0; 
        }
    } 
    return 0;
}
