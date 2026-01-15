#include "Descriptor.hpp"

Descriptor::Descriptor(const double *coord, const double *ch_arr, const double *bl_val, int num_atoms)
{
    //copy the coordinate array, charge array, bc_values & num_atoms to the Descriptor class data structures
    //check if the pointers are null and return exception

    if(coord == nullptr || ch_arr == nullptr || bl_val == nullptr)
    {
        throw std::invalid_argument("Error: arg pointers are NULL !!");
    }

    if(!num_atoms)
    {
        throw std::invalid_argument("Error: num_atoms is zero!!");
    }

    coordinates_ = torch::from_blob((void *)coord, {num_atoms, 3}, torch::kDouble);
    charge_ = torch::from_blob((void *)ch_arr, {3}, torch::kDouble);
    bl_ = torch::zeros({3,3}, torch::kDouble);
    bl_[0][0] = bl_val[0];
    bl_[1][1] = bl_val[1];
    bl_[2][2] = bl_val[2];
    desc_arr_ = torch::zeros({num_atoms,num_atoms}, torch::kDouble);
    num_atoms_ = num_atoms;
     
}

const torch::Tensor& Descriptor::get_matrix(void) const{
    return desc_arr_;
}

void Descriptor::set_coord_grad(bool flag) const{
    coordinates_.set_requires_grad(flag);
    std::cout << "coordinates requires_grad" << coordinates_.requires_grad() << std::endl;
}

void Descriptor::compute_derivative(void) {

   std::cout << "coordinates requires_grad" << coordinates_.requires_grad() << std::endl;
   std::cout << "desc_arr_req_grad" << desc_arr_.requires_grad() << std::endl;
   std::cout << "desc_arr_grad)fn" << (desc_arr_.grad_fn() != nullptr) << std::endl;

   auto output_elem = desc_arr_[3][4];
   // Compute gradient of matrix w.r.t coords
    auto grad_tensors = torch::autograd::grad(
        /* outputs */ {output_elem},
        /* inputs */  {coordinates_},
       // /* grad_outputs */ {torch::ones_like(desc_arr_)},  // d(matrix)/d(coords)
        {}, 
        /* retain_graph */ true,
        /* create_graph */ true
    );

    der_arr_ = grad_tensors[0];

    std::cout << "coords size: " << coordinates_.sizes() << std::endl;
    std::cout << "matrix size: " << desc_arr_.sizes() << std::endl;
    std::cout << "gradient size: " << der_arr_.sizes() << std::endl;

    std::cout << "gradient" << der_arr_ << std::endl;
}

