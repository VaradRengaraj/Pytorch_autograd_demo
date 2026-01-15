# Sine Matrix Descriptor and Its Derivatives

The **sine matrix**[[1]](#1) is a machine learning descriptor used in the field of
**computational chemistry** to predict molecular properties such as
**forces**, **energies**, and other observables of atomic systems.

The matrix is usually generated from:
- Atomic coordinates of shape \( N x 3 \)
- Atomic charges
- Periodic boundary box (lattice) information

---

## Sine Matrix Definition

A sine matrix element \( M_{ij} \) is defined as follows:

![Sine matrix definition](images/sine.png)

where:
- \( Z_i \) and \( Z_j \) are atomic numbers
- \( R_i \) and \( R_j \) are atomic position vectors
- \( B \) is the matrix formed by crystal lattice vectors

---
<!--
## Expansion of the \( \phi_{ij} \) Term

The interaction term \( \phi_{ij} \) is given by:

![Expansion of phi_ij](images/sine_matrix_phi_expansion.png)

where:
- \( B \) is the matrix formed by the **crystal lattice vectors**
- \( \hat{e}_k \) are the Cartesian unit vectors
- \( R_i - R_j \) is the distance vector pointing from atom \( i \) to atom \( j \)
- The norm denotes the Euclidean magnitude

This formulation ensures **periodicity** and smooth behavior under lattice
translations.

---
-->

## Derivative of the Sine Matrix Element

The derivative of a sine matrix element \( M_{ij} \) with respect to an atomic
coordinate \( R_k \) is given by:

![Derivative of sine matrix element](images/sine_derivative.png)

---
<!--
## Expansion of Terms Appearing in the Derivative

The quantities appearing in the derivative expression are defined as:

![Derivative term expansion](images/sine_matrix_derivative_expansion.png)

where:
- \( B \) is the lattice matrix
- \( \hat{e}_k \) are Cartesian unit vectors
- \( R_i - R_j \) is the interatomic distance vector

---
-->

## Description

In this small demo project, the derivative of a sine matrix element with respect
to atomic coordinates is computed using:

- **PyTorch Autograd**
- A **direct analytical implementation** (as described by the formula above)

The two results are compared to validate the correctness of the analytical
derivative.

---

## Result

Computed the derivative of an element of the sine matrix \( M_{ij} \) with respect to the coordinates \( R_{i} \) and \( R_{j} \) using pytorch.autograd and compared it with the results computed using the analytical formulas. 
The results match. 

---
## References
<a id="1">[1]</a> 
https://singroup.github.io/dscribe/latest/tutorials/descriptors/sine_matrix.html.<br/>

<!--
## Requirements

- Python
- PyTorch

---

## Purpose

This project serves as:
- A validation of analytical gradients for sine matrix descriptors
- A reference implementation for periodic descriptors in molecular machine
learning
-->
