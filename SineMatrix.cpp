#include "Descriptor.hpp"
#include <numbers>

constexpr double PI = 3.14159265358979323846;

void SineMatrix::compute_matrix(void)
{
    //Implement Sine matrix
    int i, j;
    int ind_i, ind_j;
    //double pi = std::numbers::pi;
    torch::Tensor dx, dy, dz, arg_to_sin, phi, phi2, arg_to_sin2, Num_vect, K_vect, S_vect, Sine_arg, Sine_arg_mat;
    torch::Tensor der_i, der_j;
    //double phi;

    torch::Tensor dist_vect = torch::zeros({3,1}, torch::kDouble); 
    torch::Tensor bl_inv = torch::inverse(bl_);

    for(i=0; i<num_atoms_; i++)
    {
        for(j=i; j<num_atoms_; j++)
        {
            if(i == j) //diagonal element
            {
                ind_i = i % 3;
                desc_arr_[i][i] = 0.5*torch::pow(charge_[ind_i], 2.4);   
            }
            else //off-diagonal element
            {
                ind_i = i % 3;
                ind_j = j % 3;
                 
//                dx = coordinates_[j][0] - coordinates_[i][0] 
//                         - bl_[0][0] * torch::round((coordinates_[j][0] - coordinates_[i][0])/bl_[0][0]);
                dx = coordinates_[j][0] - coordinates_[i][0];

                auto mask = dx > (bl_[0][0] / 2);
                dx = dx - mask.to(dx.dtype()) * bl_[0][0];

                mask = dx < (-bl_[0][0] / 2);
                dx = dx + mask.to(dx.dtype()) * bl_[0][0];
              

//                dy = coordinates_[j][1] - coordinates_[i][1] 
//                         - bl_[1][1] * torch::round((coordinates_[j][1] - coordinates_[i][1])/bl_[1][1]);

                dy = coordinates_[j][1] - coordinates_[i][1];

                mask = dy > (bl_[1][1] / 2);
                dy = dy - mask.to(dy.dtype()) * bl_[1][1];

                mask = dy < (-bl_[1][1] / 2);
                dy = dy + mask.to(dy.dtype()) * bl_[1][1];
            
//                dz = coordinates_[j][2] - coordinates_[i][2] 
//                         - bl_[2][2] * torch::round((coordinates_[j][2] - coordinates_[i][2])/bl_[2][2]);

                dz = coordinates_[j][2] - coordinates_[i][2];

                mask = dz > (bl_[2][2] / 2);
                dz = dz - mask.to(dz.dtype()) * bl_[2][2];

                mask = dz < (-bl_[2][2] / 2);
                dz = dz + mask.to(dz.dtype()) * bl_[2][2];

                dist_vect[0][0] = dx;
                dist_vect[1][0] = dy;
                dist_vect[2][0] = dz;
                
                arg_to_sin = PI * torch::mm(bl_inv, dist_vect);
                //phi = torch::norm(torch::mm(bl_, torch::pow(torch::sin(arg_to_sin), 2))).item<double>();
                phi = torch::norm(torch::mm(bl_, torch::pow(torch::sin(arg_to_sin), 2)));
                phi2 = 1/phi;
              
                desc_arr_[i][j] = desc_arr_[j][i] = charge_[ind_i] * charge_[ind_j] * phi2;
                //print the derivative of the element [0][2]
                if(i == 3 && j == 4)
                {
                    arg_to_sin2 = 2 * PI * torch::mm(bl_inv, dist_vect);
                    //std::cout << "size1" << arg_to_sin2.sizes() << "\n" << std::endl;
                    K_vect = torch::mm(bl_, torch::pow(torch::sin(arg_to_sin), 2));
                    //std::cout << "size2" << K_vect.sizes() << "\n" << std::endl;
                    Sine_arg = torch::sin(arg_to_sin2);
                    //std::cout << "size3" << Sine_arg.sizes() << "\n" << std::endl;
                    Sine_arg_mat = torch::diag(Sine_arg.view(-1));
                    //std::cout << "size4" << Sine_arg_mat.sizes() << "\n" << std::endl;
                    S_vect = torch::mm(bl_inv, torch::mm(Sine_arg_mat, bl_));
                    //std::cout << "size5" << S_vect.sizes() << "\n" << std::endl;
                    Num_vect = torch::mm(S_vect, K_vect);
                    //std::cout << "size6" << Num_vect.sizes() << "\n" << std::endl;
                    //std::cout << "size3" << Sine_arg.sizes() << "\n" << std::endl;
                    der_i = PI * (charge_[ind_i] * charge_[ind_j] * Num_vect)/torch::pow(phi,3);
                    //std::cout << "size7" << der_i.sizes() << "\n" << std::endl;
                    der_j = -der_i;
                    //std::cout << "size8" << der_j.sizes() << "\n" << std::endl;
                    std::cout << "der_i" << der_i << "\n" << std::endl;
                    std::cout << "der_j" << der_j << "\n" << std::endl;
                }

            }
        }
    }
}
