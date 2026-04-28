#include "integration_rules.h"
#include <iostream>
//#include "configuration.h"
#include "factory.h"


//      *************** 1d *****************************

Declare_Object(integration_rules,integration_rules_1d, 1);

integration_rules_1d::integration_rules_1d() : integration_rules()
{
  spatial_dim = 1;
  coordinates = new double[15];
  weights = new double [15];

  coordinates[0] = 0; // P0-P1
  coordinates[1] = -0.577350269189625; coordinates[2] = +0.577350269189625; // P2-P3
  coordinates[3] = -0.774596669241483; coordinates[4] = 0.0; coordinates[5] = +0.774596669241483; // P4-P5
  coordinates[6] = -0.861136311594052; coordinates[7] = -0.339981043584856;
  coordinates[8] = +0.339981043584856; coordinates[9] = +0.861136311594052; // P6-P7
  coordinates[10] = -0.906179845938664; coordinates[11] = -0.538469310105683; coordinates[12] = 0.0;
  coordinates[13] = +0.538469310105683; coordinates[14] = +0.906179845938664; // P8-P9

  weights[0] = 2;
  weights[1] = 1; weights[2] = 1;
  weights[3] = 0.555555555555556; weights[4] = 0.888888888888889; weights[5] = 0.555555555555556;
  weights[6] = 0.347854845137454; weights[7] = 0.652145154862545; weights[8] = 0.652145154862545; weights[9] = 0.347854845137454;
  weights[10] = 0.236926885056189; weights[11] = 0.478628670499365; weights[12] = 0.568888889888889; weights[13] = 0.478628670499365;
  weights[14] = 0.236926885056189;
  
  number_of_points = 0;  
}

void integration_rules_1d::activate_rule(integration::order lorder)
{
  switch ( lorder )
  {
    case integration::P0: case integration::P1:
      number_of_points = 1;
      p_c = coordinates;
      p_w = weights;    
      break;
      
    case integration::P2: case integration::P3:
      number_of_points = 2;
      p_c = coordinates + 1;
      p_w = weights + 1;
      break;
      
    case integration::P4: case integration::P5:
      number_of_points = 3;
      p_c = coordinates + 3;
      p_w = weights + 3;
      break;
      
    case integration::P6: case integration::P7:
      number_of_points = 4;
      p_c = coordinates + 6;
      p_w = weights + 6;
      break;
      
    case integration::P8: case integration::P9:
      number_of_points = 5;
      p_c = coordinates + 10;
      p_w = weights + 10;
      break;
      
    default:
      //parallel::print_problem("Integration rule of order greater than 9 is not implemented in 1D");
      break;       
  }
}


//      *************** 2d *****************************

Declare_Object(integration_rules,integration_rules_2d,2);

integration_rules_2d::integration_rules_2d() : integration_rules()
{
  spatial_dim = 2;
  coordinates = new double[84];
  weights = new double [42];
  
  weights[0] = +0.5000000000000000; 
  coordinates[0] = +0.3333333333333333; coordinates[1] = +0.3333333333333333; //P0-P1
  
  weights[1] = +0.1666666666666667; weights[2] = +0.1666666666666667; weights[3] = +0.1666666666666667; 
  coordinates[2] = +0.6666666666666667; coordinates[3] = +0.1666666666666667; 
  coordinates[4] = +0.1666666666666667; coordinates[5] = +0.6666666666666667; 
  coordinates[6] = +0.1666666666666667; coordinates[7] = +0.1666666666666667; //P2
  
  weights[4] = -0.2812500000000000; weights[5] = +0.2604166666666667; weights[6] = +0.2604166666666667; 
  weights[7] = +0.2604166666666667; 
  coordinates[8] = +0.3333333333333333; coordinates[9] = +0.3333333333333333; 
  coordinates[10] = +0.2000000000000000; coordinates[11] = +0.2000000000000000; 
  coordinates[12] = +0.2000000000000000; coordinates[13] = +0.6000000000000000; 
  coordinates[14] = +0.6000000000000000; coordinates[15] = +0.2000000000000000; //P3
  
  weights[8] = +0.1116907948390055; weights[9] = +0.1116907948390055; weights[10] = +0.1116907948390055; 
  weights[11] = +0.0549758718276610; weights[12] = +0.0549758718276610; weights[13] = +0.0549758718276610; 
  coordinates[16] = +0.108103018168070; coordinates[17] = +0.445948490915965; 
  coordinates[18] = +0.445948490915965; coordinates[19] = +0.108103018168070; 
  coordinates[20] = +0.445948490915965; coordinates[21] = +0.445948490915965; 
  coordinates[22] = +0.816847572980459; coordinates[23] = +0.091576213509771; 
  coordinates[24] = +0.091576213509771; coordinates[25] = +0.816847572980459; 
  coordinates[26] = +0.091576213509771; coordinates[27] = +0.091576213509771; //P4
  
  weights[14] = +0.0254224531851035; weights[15] = +0.0254224531851035; weights[16] = +0.0254224531851035; 
  weights[17] = +0.0583931378631895; weights[18] = +0.0583931378631895; weights[19] = +0.0583931378631895; 
  weights[20] = +0.0414255378091870; weights[21] = +0.0414255378091870; weights[22] = +0.0414255378091870; 
  weights[23] = +0.0414255378091870; weights[24] = +0.0414255378091870; weights[25] = +0.0414255378091870; 
  coordinates[28] = +0.873821971016996; coordinates[29] = +0.063089014491502; 
  coordinates[30] = +0.063089014491502; coordinates[31] = +0.873821971016996; 
  coordinates[32] = +0.063089014491502; coordinates[33] = +0.063089014491502; 
  coordinates[34] = +0.501426509658179; coordinates[35] = +0.249286745170910; 
  coordinates[36] = +0.249286745170910; coordinates[37] = +0.501426509658179; 
  coordinates[38] = +0.249286745170910; coordinates[39] = +0.249286745170910; 
  coordinates[40] = +0.636502499121399; coordinates[41] = +0.310352451033785; 
  coordinates[42] = +0.636502499121399; coordinates[43] = +0.053145049844816; 
  coordinates[44] = +0.310352451033785; coordinates[45] = +0.636502499121399; 
  coordinates[46] = +0.310352451033785; coordinates[47] = +0.053145049844816; 
  coordinates[48] = +0.053145049844816; coordinates[49] = +0.310352451033785; 
  coordinates[50] = +0.053145049844816; coordinates[51] = +0.636502499121399; //P5-P6
  
  weights[26] = +0.0721578038388935; weights[27] = +0.0475458171336425; weights[28] = +0.0475458171336425; 
  weights[29] = +0.0475458171336425; weights[30] = +0.0516086852673590; weights[31] = +0.0516086852673590; 
  weights[32] = +0.0516086852673590; weights[33] = +0.0162292488115990; weights[34] = +0.0162292488115990; 
  weights[35] = +0.0162292488115990; weights[36] = +0.0136151570872175; weights[37] = +0.0136151570872175; 
  weights[38] = +0.0136151570872175; weights[39] = +0.0136151570872175; weights[40] = +0.0136151570872175; 
  weights[41] = +0.0136151570872175; 
  coordinates[52] = +0.333333333333333; coordinates[53] = +0.333333333333333; 
  coordinates[54] = +0.081414823414454; coordinates[55] = +0.459292588292723; 
  coordinates[56] = +0.459292588292723; coordinates[57] = +0.081414823414454; 
  coordinates[58] = +0.459292588292723; coordinates[59] = +0.459292588292723; 
  coordinates[60] = +0.658861384496480; coordinates[61] = +0.170569307751760; 
  coordinates[62] = +0.170569307751760; coordinates[63] = +0.658861384496480; 
  coordinates[64] = +0.170569307751760; coordinates[65] = +0.170569307751760; 
  coordinates[66] = +0.898905543365938; coordinates[67] = +0.050547228317031; 
  coordinates[68] = +0.050547228317031; coordinates[69] = +0.898905543365938; 
  coordinates[70] = +0.050547228317031; coordinates[71] = +0.050547228317031; 
  coordinates[72] = +0.008394777409958; coordinates[73] = +0.263112829634638; 
  coordinates[74] = +0.008394777409958; coordinates[75] = +0.728492392955404; 
  coordinates[76] = +0.263112829634638; coordinates[77] = +0.008394777409958; 
  coordinates[78] = +0.263112829634638; coordinates[79] = +0.728492392955404; 
  coordinates[80] = +0.728492392955404; coordinates[81] = +0.008394777409958; 
  coordinates[82] = +0.728492392955404; coordinates[83] = +0.263112829634638;  // P7 - P8
  
  
  number_of_points = 0;  
}

void integration_rules_2d::activate_rule(integration::order lorder)
{
  switch ( lorder )
  {
    case integration::P0: case integration::P1:
      number_of_points = 1;
      p_c = coordinates;
      p_w = weights;    
      break;
      
    case integration::P2:
      number_of_points = 3;
      p_c = coordinates + 2;
      p_w = weights + 1;
      break;
      
    case integration::P3:
      number_of_points = 4;
      p_c = coordinates + 8;
      p_w = weights + 4;
      break;
      
    case integration::P4:
      number_of_points = 6;
      p_c = coordinates + 16;
      p_w = weights + 8;
      break;
      
    case integration::P5: case integration::P6:
      number_of_points = 12;
      p_c = coordinates + 28;
      p_w = weights + 14;
      break;
      
    case integration::P7: case integration::P8:
      number_of_points = 16;
      p_c = coordinates + 52;
      p_w = weights + 26;
      break;
      
    default:
      //parallel::print_problem("Integration rule of order greater than 8 is not implemented in 2D");
      break;       
  }
}

//      *************** 3d *****************************

Declare_Object(integration_rules,integration_rules_3d,3);

integration_rules_3d::integration_rules_3d() : integration_rules()
{
  spatial_dim = 3;
  coordinates = new double[63];
  weights = new double [21];
  
  weights[0] = +0.1666666666666667; 
  coordinates[0] = +0.250000000000000; coordinates[1] = +0.250000000000000; coordinates[2] = +0.250000000000000; //P0-P1
  
  weights[1] = +0.0416666666666667; weights[2] = +0.0416666666666667; weights[3] = +0.0416666666666667; 
  weights[4] = +0.0416666666666667; 
  coordinates[3] = +0.1381966011250105; coordinates[4] = +0.1381966011250105; coordinates[5] = +0.1381966011250105; 
  coordinates[6] = +0.1381966011250105; coordinates[7] = +0.1381966011250105; coordinates[8] = +0.5854101966249685; 
  coordinates[9] = +0.1381966011250105; coordinates[10] = +0.5854101966249685; coordinates[11] = +0.1381966011250105; 
  coordinates[12] = +0.5854101966249685; coordinates[13] = +0.1381966011250105; coordinates[14] = +0.1381966011250105; //P2
  
  weights[5] = +0.008395632350020469; weights[6] = +0.008395632350020469; weights[7] = +0.008395632350020469; 
  weights[8] = +0.008395632350020469; weights[9] = +0.011090344772215398; weights[10] = +0.011090344772215398; ; 
  weights[11] = +0.011090344772215398; weights[12] = +0.011090344772215398; weights[13] = +0.011090344772215398; 
  weights[14] = +0.011090344772215398; weights[15] = +0.011090344772215398; weights[16] = +0.011090344772215398; 
  weights[17] = +0.011090344772215398; weights[18] = +0.011090344772215398; weights[19] = +0.011090344772215398; 
  weights[20] = +0.011090344772215398; 
  coordinates[15] = +0.7716429020672371; coordinates[16] = +0.07611903264425430; coordinates[17] = +0.07611903264425430; 
  coordinates[18] = +0.07611903264425430; coordinates[19] = +0.7716429020672371; coordinates[20] = +0.07611903264425430; 
  coordinates[21] = +0.07611903264425430; coordinates[22] = +0.076119032644254; coordinates[23] = 30+0.7716429020672371; 
  coordinates[24] = +0.07611903264425430; coordinates[25] = +0.07611903264425430; coordinates[26] = +0.07611903264425430; 
  coordinates[27] = +0.1197005277978019; coordinates[28] = +0.07183164526766925; coordinates[29] = +0.4042339134672644; 
  coordinates[30] = +0.1197005277978019; coordinates[31] = +0.4042339134672644; coordinates[32] = +0.07183164526766925; 
  coordinates[33] = +0.1197005277978019; coordinates[34] = +0.4042339134672644; coordinates[35] = +0.4042339134672644; 
  coordinates[36] = +0.07183164526766925; coordinates[37] = +0.1197005277978019; coordinates[38] = +0.4042339134672644; 
  coordinates[39] = +0.07183164526766925; coordinates[40] = +0.4042339134672644; coordinates[41] = +0.1197005277978019; 
  coordinates[42] = +0.07183164526766925; coordinates[43] = +0.4042339134672644; coordinates[44] = +0.4042339134672644; 
  coordinates[45] = +0.4042339134672644; coordinates[46] = +0.1197005277978019; coordinates[47] = +0.07183164526766925; 
  coordinates[48] = +0.4042339134672644; coordinates[49] = +0.1197005277978019; coordinates[50] = +0.4042339134672644; 
  coordinates[51] = +0.4042339134672644; coordinates[52] = +0.07183164526766925; coordinates[53] = +0.1197005277978019; 
  coordinates[54] = +0.4042339134672644; coordinates[55] = +0.07183164526766925; coordinates[56] = +0.4042339134672644; 
  coordinates[57] = +0.4042339134672644; coordinates[58] = +0.4042339134672644; coordinates[59] = +0.1197005277978019; 
  coordinates[60] = +0.4042339134672644; coordinates[61] = +0.4042339134672644; coordinates[62] = +0.07183164526766925; // P3 - P4
  
  
  number_of_points = 0;  
}

void integration_rules_3d::activate_rule(integration::order lorder)
{
  switch ( lorder )
  {
    case integration::P0: case integration::P1:
      number_of_points = 1;
      p_c = coordinates;
      p_w = weights;    
      break;
      
    case integration::P2:
      number_of_points = 4;
      p_c = coordinates + 3;
      p_w = weights + 1;
      break;
      
    case integration::P3: case integration::P4:
      number_of_points = 16;
      p_c = coordinates + 15;
      p_w = weights + 5;
      break;

    default:
      //parallel::print_problem("Integration rule of order greater than 4 is not implemented in 3D");
      break;       
  }
}
