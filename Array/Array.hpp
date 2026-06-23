#pragma once
#include <cstdlib>
#include <iostream>
#include <memory.h>
#include "../init.hpp"
#include "../Stack/Stack.hpp"

namespace adapp {

    template<typename T>
    class Array{
    public:
        Array(){
            this->variableSize=sizeof(T);

            this->data=static_cast<T*>(malloc(HEAP_BLOCK_SIZE));
            this->dataMax+=HEAP_BLOCK_SIZE;

            #ifdef M_64
            this->vairableIndexList=static_cast<unsigned long long*>(malloc(HEAP_BLOCK_SIZE));
            #else
            this->vairableIndexList=static_cast<unsigned int*>(malloc(HEAP_BLOCK_SIZE));
            #endif
            this->indexListMax+=HEAP_BLOCK_SIZE;
        }

        void add(T variable){
            #ifdef M_64
            unsigned long long index;
            #else
            unsigned int index;
            #endif

            if(!freeBlocks.isStackEmpty()){
                index = freeBlocks.pop();

                data[index]=variable;

            }
            else{
                if((variableSize*(variableCount+1))>dataMax)
                    data=static_cast<T*>(realloc(data,dataMax+=HEAP_BLOCK_SIZE));
                    
                data[variableCount]=variable;
                index=variableCount;
                
            }


            #ifdef M_64
            if((index*8)>=indexListMax)
                vairableIndexList=static_cast<unsigned long long*>(realloc(vairableIndexList,indexListMax+=HEAP_BLOCK_SIZE));
            #else
            if((index*4)>=indexListMax)
                vairableIndexList=static_cast<unsigned int*>(realloc(vairableIndexList,indexListMax+=HEAP_BLOCK_SIZE));
            #endif

            vairableIndexList[variableCount]=index;
            variableCount++;
        }

        #ifdef M_64
        T get(unsigned long long index){
            if(index>=variableCount){
                std::cerr<<"ADAPP: Array: There is no variable at this index!";
            }

            return data[vairableIndexList[index]];
        }

        void remove(unsigned long long index){
            if(index>=variableCount){
                std::cerr<<"ADAPP: Array: There is no variable at this index!";
            }            

            freeBlocks.push(vairableIndexList[index]);

            for(unsigned long long i = index;i<variableCount;i++)
                vairableIndexList[i]=vairableIndexList[i+1];
            
            variableCount--;
        }

        #else
        T get(unsigned int index){
            if(index>=variableCount){
                std::cerr<<"ADAPP: Array: There is no variable at this index!";
            }

            return data[vairableIndexList[index]];
        }

        void remove(unsigned int index){
            if(index>=variableCount){
                std::cerr<<"ADAPP: Array: There is no variable at this index!";
            }            

            freeBlocks.push(index);

            for(unsigned int i = index;i<variableCount;i++)
                vairableIndexList[i]=vairableIndexList[i+1];
            
            variableCount--;
        }
        #endif
        
        

    private:

        T* data;
        
    #ifdef M_64
        Stack<unsigned long long> freeBlocks;//variable blocks(index). not heap

        unsigned long long* vairableIndexList;
    
        unsigned long long variableSize=0;
        unsigned long long variableCount=0;
        
        unsigned long long dataMax=0;
        unsigned long long indexListMax=0;
    #else
        Stack<unsigned int> freeBlocks;

        unsigned int* vairableIndexList;

        unsigned int variableSize;
        unsigned int variableCount=0;

        unsigned int dataMax=0;
        unsigned int indexListMax=0;
    #endif
    };

}