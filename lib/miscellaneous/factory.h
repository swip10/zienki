#ifndef _FACTORY_H_
#define _FACTORY_H_

#include <iostream>
#include <string>
#include <map>

using namespace  std;

typedef void* (*FACTORY_FUNC)(void);

class FACTORY {
  private:
     static FACTORY* instance;
     static map<string,FACTORY_FUNC>* object_generator;
     
  public:
    ~FACTORY() { delete object_generator; }
     static FACTORY& Instance();

     void* make_object(const string& base,const string& key)const;
     FACTORY_FUNC get_object_generator(const string& base,const string& key)const;

     void  declare_object(const string& base, const string& key, FACTORY_FUNC FUNC);
};

class FACTORY_PIECE {
   public :
      FACTORY_PIECE(const string& base, const string& key, FACTORY_FUNC FUNC);
};

#define STR(A) #A
#define CONCAT(str1,str2) str1 str2
#define CAT( A, B ) A ## B
#define SELECT( NAME, NUM ) CAT( NAME ## _, NUM )

#define GET_COUNT( _1, _2, _3, _4, COUNT, ... ) COUNT
#define VA_SIZE( ... ) GET_COUNT( __VA_ARGS__, 4, 3, 2, 1 )
#define VA_SELECT( NAME, ... ) SELECT( NAME, VA_SIZE(__VA_ARGS__) )(__VA_ARGS__)

#define Declare_Object( ... ) VA_SELECT( Declare_Object, __VA_ARGS__ )
#define Create_Object( ... ) VA_SELECT( Create_Object, __VA_ARGS__ )
#define Get_Object_Generator( ... ) VA_SELECT( Get_Object_Generator, __VA_ARGS__ )

#define Declare_Object_3(BASE,OBJECT,key) \
    static void* OF##BASE##key##OBJECT() { BASE *b = new OBJECT(); return(b); }  \
    static FACTORY_PIECE OFP##BASE##key##OBJECT(#BASE,#key,OF##BASE##key##OBJECT);

#define Declare_Object_4(BASE,OBJECT,key,type) \
    static void* OF##BASE##key##type##OBJECT() { BASE<type> *b = new OBJECT<type>(); return(b); }  \
    static FACTORY_PIECE OFP##BASE##key##type##OBJECT(#BASE,STR(key##type),OF##BASE##key##type##OBJECT);    

#define Create_Object_2(BASE,key) \
     (BASE*)(FACTORY::Instance().make_object(#BASE,key))

#define Create_Object_3(BASE,key,type) \
     (BASE<type> *)(FACTORY::Instance().make_object(#BASE,CONCAT(key,STR(type))))
     
#define Get_Object_Generator_2(BASE,key) \
     (FACTORY_FUNC)(FACTORY::Instance().get_object_generator(#BASE,key))

#define Get_Object_Generator_3(BASE,key,type) \
     (FACTORY_FUNC)(FACTORY::Instance().get_object_generator(#BASE,CONCAT(key,STR(type))))
#endif
