#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>


int twod_to_oned(int row, int col, int rowlen){
    return row*rowlen+col;
}


int mfind(int n, const std::vector<int>& v){
    for (int i=0; i<v.size(); i++){
        if (v[i]==n){
            return i;
        }
    }
    return -1;
}

bool check_sequence(const std::vector<int>& v){
   for (int i=1; i<=v.size(); i++){
        if (mfind(i,v)==-1){
            return false;
         }
    }
return true;
}

void get_row(int r, const std::vector<int>& in, std::vector<int>& out){
    for (int column=0; column<std::sqrt(in.size()); column++){
        out.push_back(in[twod_to_oned(r, column, std::sqrt(in.size()))]);
    }
}

void get_col(int c, const std::vector<int>& in, std::vector<int>& out){
    for (int row=0; row<(std::sqrt(in.size())); row++){
        out.push_back(in[twod_to_oned(row, c, std::sqrt(in.size()))]);
    }
}

void get_subsq_from_coord(int ir, int ic, const std::vector<int>& in, std::vector<int>& out){
    int sudoku_side_len = std::sqrt(in.size());
    int subs_side_len = std::sqrt(sudoku_side_len);

    for(int i = ir; i < ir + subs_side_len; i++){
        for(int j = ic; j < ic + subs_side_len; j++){
            //std::cout << "DEBUG" << i << " " << j << " " << in[twod_to_oned(i, j, sudoku_side_len)] << std::endl;
            out.push_back(in[twod_to_oned(i, j, sudoku_side_len)]);// ~= in[i][j]
        }
        //think of it as a matrix then use the twod_to_oned function to convert it to 1-D
    }

}

void get_subsq(int subs, const std::vector<int>& in, std::vector<int>& out){
    // write your code here

    int sudoku_side_len = std::sqrt(in.size());
    int subs_side_len = std::sqrt(sudoku_side_len);

    int ir = 0, ic = 0;


    for(int i = 0; i < subs; i++){
        ic = ic + subs_side_len;
        if(ic == sudoku_side_len){
            ic = 0;
            ir = ir + subs_side_len;
        }
    }

    // find ir and ic

    get_subsq_from_coord(ir, ic, in, out);
    //can just do this!!
}

bool valid_sudoku(const std::vector<int>& g){
    int side = std::sqrt(g.size()); 
    std::vector<int> seq;

    // for each row...
    for(int i = 0; i < side; i++){
        seq.clear();
        get_row(i, g, seq);

        if(!check_sequence(seq)){ 
            return false;
        }
    }

    // for each column...
    for(int i = 0; i < side; i++){
        seq.clear();
        get_col(i, g, seq);

        if (!check_sequence(seq)){
            return false;
        }
    }

    // for each subsquare...
   for(int i = 0; i < side; i++){
        seq.clear();
        get_subsq(i, g, seq);

        if (!check_sequence(seq)){
            return false;
        }

    }

    return true;
}

int main(int argc, char* argv[]){

    if(argc != 2){
        std::cout << "one argument needed" << std::endl;
        return EXIT_FAILURE;
    }

    std::vector<int> s;

    // beginning of block of code reading the sudoku from the text file

    std::ifstream infile;
    infile.open(argv[1]);

    if(!infile.is_open()){
        std::cout << "error, can't open input file" << std::endl;
        return EXIT_FAILURE;
    }

    int tmp;

    while(infile >> tmp){
        s.push_back(tmp);
    }
    // end of block of code reading the sudoku from the text file
    // we now have the content of the sudoku in vector s

    int side = std::sqrt(s.size());
    // assuming it is a valid square grid in terms of size
    // (if it isn't, the program will not work properly, which is expected)

    // printing the content of the sudoku (as a square);
    // the sudoku is stored as a one-dimensional vector
    // but the vector can be indexed using two indices
    // by converting the indices of a two dimensional representation
    // into the corresponding one-dimensional index (using our function twod_to_oned)

    for(int i = 0; i < side; i++){
        for(int j = 0; j < side; j++){
            std::cout << s[twod_to_oned(i, j, side)] << " ";
        }
        std::cout << std::endl;
    }

    // calling the function checking if the sudoku is a valid one:

    bool valid = valid_sudoku(s);

    if(valid){
        std::cout << "valid" << std::endl;
    }
    else{
        std::cout << "not valid" << std::endl; 
    }

}


