#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_

#include <iostream>

using namespace std;

namespace constants
{
  const double precision = 1.0e-12;
  const int ZERO = 0;
}

namespace approximation
{
  typedef enum
  {
    NODE = 0,
    EDGE = 1,
    FACE = 2,
    ELEMENT = 3       
  } geometric_entity;
  
  typedef enum
  {
    TYPE_NULL = -1,
    VERTEX = 0,
    LINE = 1,
    TRIANGLE = 2,
    QUAD = 3,
    TETRA = 4,
    HEXA = 5,
    Q_LINE = 6,
    Q_TRIANGLE = 7,
    Q_QUAD = 8,
    Q_TETRA = 9,
    Q_HEXA = 10     
  } cell_type;
  
  typedef enum
  {            
    P0 = 0,
    P1 = 1,
    P2 = 2
  } type;
  
//  static cell_type get_cell_type(const int& dim, const int& D) // to be changed
//  {
//      switch ( dim+D )
//      {
//          case 0 : return VERTEX;
//          case 3 : return LINE;
//          case 4 : return Q_LINE;
//          case 5 : return TRIANGLE;
//          case 6 : return QUAD;
//          case 7 : return TETRA;
//          case 8 : return Q_TRIANGLE;
//          case 10 : return Q_QUAD;
//          case 11 : return HEXA;
//          case 13 : return Q_TETRA;
//          default : break;
//      }
      
//      return TYPE_NULL;
//  }
  
//  static const char* convert_geometric_entity_2_char(const geometric_entity& lentity)
//  {
//    switch ( lentity )
//    {
//      case NODE : return "NODE";
//      case EDGE : return "EDGE";
//      case FACE : return "FACE";
//      case ELEMENT : return "ELEMENT";
//      default : break;
//    }
    
//    return 0;
//  }
  
//  static const char* convert_cell_type_2_char(const cell_type lcell_type)
//  {
//    switch ( lcell_type )
//    {
//        case VERTEX : return "VERTEX";
//        case LINE : return "LINE";
//        case TRIANGLE : return "TRIANGLE";
//        case QUAD : return "QUAD";
//        case TETRA : return "TERA";
//        case HEXA : return "HEXA";
//        case Q_LINE : return "Q_LINE";
//        case Q_TRIANGLE : return "Q_TRIANGLE";
//        case Q_QUAD : return "Q_QUAD";
//        case Q_TETRA : return "Q_TETRA";
//        case Q_HEXA : return "Q_HEXA";
//        default : break;
//    }
    
//    return 0;
//  }
  
//  static std::string convert_cell_type_2_string(const approximation::cell_type lcell_type)
//  {
//    return approximation::convert_cell_type_2_char(lcell_type);
//  }
}

inline string IDconst(approximation::type arg1, int arg2)
{
  return to_string(10*arg1 + arg2);
}

inline string IDconst(int arg1)
{
  return to_string(arg1);
}


namespace integration
{
  typedef enum
  {    
    DEFAULT = -1,
    P0 = 0,
    P1 = 1,
    P2 = 2,
    P3 = 3,
    P4 = 4,
    P5 = 5,
    P6 = 6,
    P7 = 7,
    P8 = 8,
    P9 = 9
  } order; 
  
//  static order convert_int_2_order(int& linteger)
//  {
//    switch ( linteger )
//    {
//      case 0 : return P0;
//      case 1 : return P1;
//      case 2 : return P2;
//      case 3 : return P3;
//      case 4 : return P4;
//      case 5 : return P5;
//      case 6 : return P6;
//      case 7 : return P7;
//      case 8 : return P8;
//      case 9 : return P9;
//      default: break;
//    }
//    return DEFAULT;
//  }
  
}

namespace zienkiError
{
    class NotImplementedException : public logic_error
    {
    public:
        NotImplementedException () : logic_error{"Function not yet implemented."} {}
    };
}

#endif
