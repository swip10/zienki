#ifndef _CONFIGURATION_H_
#define _CONFIGURATION_H_

#include <streambuf>
#include <iostream>


namespace configuration 
{
  const int threshold = 3;
 
  class mystreambuf: public std::streambuf
  {   
  };

  static mystreambuf nostreambuf;
  static std::ostream nocout(&nostreambuf);

  /*
  static std::ostream& Cout(int i)
  {
    return ( (i >= threshold ? std::cout : nocout ) );    
  }
  */
  
  const int integration_rules_max = 10; 
}

// #define log(x) ((x >= configuration::threshold)? std::cout : configuration::nocout)

#endif
