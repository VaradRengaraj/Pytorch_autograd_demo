#include <torch/torch.h>
#include <iostream>

//Base class
class Descriptor {
protected:
    torch::Tensor coordinates_;    // coordinates tensor
    torch::Tensor charge_;   // charge array
    torch::Tensor bl_;       // boundary conditions
    torch::Tensor desc_arr_; // descriptor matrix array
    torch::Tensor der_arr_;  // derivatives
    torch::Tensor der_query_;// queries derivative
    int num_atoms_;          // number of atoms

public:
    // Constructor takes coordinates array, charge array and the boundry values array
    Descriptor(const double *coord, const double *ch_arr, const double *bc_val, int num_atoms);

    // set requires grad flag(TRUE or FALSE)
    void set_coord_grad(bool flag) const;

    // Abstract interace 
    // Compute the descriptor matrix
    virtual void compute_matrix(void) = 0;   
    
    // get the computed matrix descriptor
    const torch::Tensor& get_matrix(void) const;

    // Compute the derivative of the matrix elements w.r.t coordinates
    void compute_derivative(void);
};


class SineMatrix : public Descriptor{
public:
    using Descriptor::Descriptor; //inherit constructor

    // Implement Sine Matrix
    void compute_matrix(void) override;

};


