#include "string.h"

String::String(const char* str){
    if(str == nullptr){
        m_size = 0;
        m_str = new char[1];
        *m_str = '\0';
    }else{
        m_size = 0;
        while(*(str+m_size) != '\0'){
            ++m_size;
        }
        m_str = new char[m_size+1];
        for(size_t i=0; i<m_size; ++i ){
            *(m_str+i) = *(str+i); 
        }
    }
}

String::String(size_t n, char c){
    m_size = n;
    m_str = new char[n+1];
    size_t i = 0;
    while(i<n){
        *(m_str+i) = c;
        ++i;
    }
    *(m_str+i) = '\0';
}

void String::append(String &other){
    size_t new_size = m_size + other.m_size;
    char *new_str = new char[new_size+1];
    size_t i = 0;
    while(i<m_size){
        *(new_str + i) = *(m_str+i);
        ++i;
    }
    while(i<new_size){
        *(new_str + i) = *(m_str+i);
        ++i;
    }
    *(new_str+i) = '\0';
    delete[] m_str;
    m_str = new_str;
    m_size = new_size;
}

String::String(const String &other){
    m_size = other.m_size;
    m_str = new char[m_size + 1];
    size_t i = 0;
    while(i<m_size){
        *(m_str+i) = *(other.m_str+i);
        ++i;
    }
    *(m_str+i) = '\0';
}

//String &operator=(const String &other){
//    String copy(other);  
//}

String::~String(){
    delete[] m_str;
    m_str = nullptr;
}