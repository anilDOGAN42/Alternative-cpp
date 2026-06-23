#pragma once
#include "../init.hpp"
#include <cstdlib>
#include <iostream>

namespace adapp {

    template <typename T>
    class Stack{
    public:
        Stack(){
            this->variableSize=sizeof(T);
            this->data=static_cast<T*>(malloc(HEAP_BLOCK_SIZE));
            this->max=HEAP_BLOCK_SIZE;
        }

        void push(T variable){
            if((variableSize*(last+1))>max){
                data=static_cast<T*>(realloc(data, max+=HEAP_BLOCK_SIZE));
            }

            data[last]=variable;
            last++;

        }

        T pop(){
            if(last==0){
                std::cerr<<"ADAPP: Stack: There is no variable in stack!";
                return 0;
            }

            return data[--last];
        }

        bool isStackEmpty(){
            return last==0;
        }

    private:
        T* data;

        #if defined M_64
        unsigned long long variableSize;
        unsigned long long last=0;
        unsigned long long max=0;
        #else
        unsigned int variableSize;
        unsigned int last=0;
        unsigned int max=0;
        #endif
    };

}