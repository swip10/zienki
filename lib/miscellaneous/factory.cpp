#include "factory.h"

#include <iostream>
#include <sstream>
#include "configuration.h"

using namespace std;

map<string,FACTORY_FUNC>* FACTORY::object_generator = 0;

FACTORY* FACTORY::instance=NULL;

FACTORY& FACTORY::Instance()
{
  if(instance==NULL) instance=new FACTORY();
  return *instance;
}

//------------------------------------------------------------
void FACTORY::declare_object(const string& base, const string& key, FACTORY_FUNC FUNC)
{
  if ( !object_generator )
    object_generator = new map<string,FACTORY_FUNC>;
  
  string aux = base + key;

  pair<map<string,void*(*)(void)>::iterator,bool> ret;
  ret = object_generator->insert(pair<string,FACTORY_FUNC>(aux,FUNC));

  if ( ret.second == false )
  {
    ostringstream os;
    os << "Problem in factory.h: Two objects have been declared using the same keyword" << aux.c_str();
    throw runtime_error(os.str());
  }
}

//------------------------------------------------------------
void* FACTORY::make_object(const string& base, const string& key) const
{
  return (get_object_generator(base,key))();
}

//-------------------------------------------------------------
FACTORY_FUNC FACTORY::get_object_generator(const string& base, const string& key) const
{
  string aux = base + key;
  map<string,FACTORY_FUNC>::iterator it = object_generator->find(aux);
  if ( it != object_generator->end() )
    return *it->second;
   
  ostringstream os;
  os << "Problem in factory.h: Object with key " << aux.c_str() << ", of base " << base.c_str() << " has never been declared!";
  throw runtime_error(os.str());  
  return NULL;
}



//------------------------------------------------------------
FACTORY_PIECE::FACTORY_PIECE(const string& base, const string& key, FACTORY_FUNC FUNC)
{
      FACTORY::Instance().declare_object(base,key,FUNC);      
}

