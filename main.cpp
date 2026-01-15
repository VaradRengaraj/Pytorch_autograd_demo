#include<iostream>
#include<fstream>
#include<string>
#include<sstream>
#include "Descriptor.hpp"

using namespace std;

double *coord_;
double *bc_;
int num_atoms;

int parse_from_third_line(const string &line, int lcount)
{
    stringstream ss(line);
    string word;
    int count = 0;
    double *coord = coord_+(lcount-1)*3;

    //cout << "line" << line << endl;
    //cout << "coord " << coord << endl;

    if(!coord)
    {
        cerr << "error with the memory passed to the function" << endl;
        return -1;
    }

    word = ss.str();

    if(!word.size())
    {
        cerr << "the coord file does not have required contents" << endl;
        return -1;
    }

    while(ss >> word)
    {
        count++;
        if(count == 1){
            if((word != "O") && (word != "H")){
                //cout << "from third line the coord file should contain atom"
                //    "information (O|H|H)" << endl;
                return -1;
            }
        }
        else
        { 
            //cout << "stod(word)" << stod(word) << endl;
            *(coord+count-2) = stod(word); 
        }
    }    
        
    if(count == 4)
    {    
        return 0;
    }
    else
    {
        cerr << "second line of the coord file should contain exactly"
                " 4 words" << endl;

        return -1;
    }
}


int parse_second_line(const string &line)
{
    stringstream ss(line);
    string word;
    int count = 0;

    word = ss.str();
    if(!word.size())
    {
        cerr << "the coord file does not have required contents" << endl;
        return -1;
    }

    while(ss >> word)
    {
        count++;
        if(count == 1){
            if(!(word == "BOX")){
                //cout << "second line of the coord file should contain bc"
                //    "information" << endl;
                return -1;
            }
            else
            {
                bc_ = new double[3];
            }
        }
        else
        {
            bc_[count-2] = stod(word); 
        }
    }    
        
    if(count == 4)
    {    
        return 0;
    }
    else
    {
        cerr << "second line of the coord file should contain exactly"
                " 4 words" << endl;

        if(bc_)
        {    
            delete[] bc_;
        }
        return -1;
    }
    
}

int parse_first_line(const string &line)
{
    stringstream ss(line);
    string word;
    int num_atoms;
    int count = 0;

    word = ss.str();
    if(!word.size())
    {
        cerr << "the coord file does not have the number of atoms" << endl;
        return -1;
    }

    while(ss >> word)
    {                
        count++;
        if(count == 1)
        {
            for(char ch: word)
            {
                if(!(isdigit(ch)))
                {
                    cerr << "first line should contain a num_atoms(numeral)," 
                         "if not, it is not a valid format" << endl;
                    return -1;
                }
            }
            num_atoms = stod(word);
        }
        else break;        
    }
   
    if(count > 1)
    {
        cerr << "first line should contain 1 word: size of the system"
            " if not, it is not a valid format" << endl;
        return -1;
    }

    return num_atoms;
}

double* parse_file(const string &file_name)
{
    ifstream file(file_name);
    int count=0;
    //int num_atoms;
    int ret;
    double *coord;

    if(!file.is_open()){
        cerr << "Eror: Could not open the coordinate frame file!" << endl;
    }

    string line;

    while(getline(file, line)) {
        count++;

        if(count == 1){
            //first line: parse the number of atoms and allocate double [n*3]
            //array to store the coordinate frame
            num_atoms = parse_first_line(line);
            //cout << "num_atoms " << num_atoms << endl;
            coord_ = new double[num_atoms*3];
        }
        else if(count == 2){
            //second line: parse the box dimensions if it is a pbc md simulation
            parse_second_line(line);
            //cout << "bc values " << bc_[0] << " " << bc_[1] << " " << bc_[2] << endl;       
        }
        else{
           //from third line parse the coordinates of the atoms
           ret = parse_from_third_line(line, count-2);
           #if 0
               cout << "coord samples " << endl;
               cout << "\n" << endl;
               //cout << "\n" << endl;
               //for(int i=0; i<10; i++)
               //{
                   coord = coord_;
                   cout << *(coord+(count-3)*3) << " " << *(coord+(count-3)*3+1) << " " << *(coord+(count-3)*3+2) << endl;
                   cout << "\n" << endl;
               //}
           #endif
        }    
    }

    //delete[] bc_;
    //delete[] coord_;
    file.close();
    return NULL;

}

int main()
{
    string file_name = "coord_frame_new.out";    
    Descriptor *desc;  
    double *chr;
    //const torch::Tensor &mat; 
    int i,j;
 
    parse_file(file_name);

    chr = new double[3];
    chr[0] = 8; chr[1] = 1; chr[2] = 1;
    desc = new SineMatrix(coord_, chr, bc_, num_atoms);

    desc->set_coord_grad(true);
    desc->compute_matrix();
    const torch::Tensor &mat = desc->get_matrix();

    #if 0 //print 10x10 elements of the computed sine matrix
        for(i=0; i<9; i++)
        {
            for(j=0; j<9; j++)
            {
                std::cout << mat[i][j] << "  " << std::endl;
            }
            std::cout << "\n" << std::endl;
        }
    #endif
    desc->compute_derivative();
 
    delete[] bc_;
    delete[] coord_;
    delete[] chr;

    return 0;
}
