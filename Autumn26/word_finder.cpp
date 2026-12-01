# include <iostream>
# include <vector>
# include <string>


std:: string extract_column (int column, const std::vector <std::string>& grid){
    std::string col;
    //not a vector of type str cos you cant pushback character into a list of strings
    //dont put in parameter unless the result goes out through a parameter then the function has nothing to return, so it should be void, and pass it by reference
    for (int row =0; row<grid.size(); row++){
        col.push_back(grid[row][column]);
    }
    return col;
}


bool matches_at(const std::string& line, const std::string& word, int start){
    if (start + word.size() > line.size()){
        return false;
    }
    for (int letter= 0; letter<word.size(); letter++){
        if (word[letter]!= line [start+letter]){
            return false;
            }
        }
    return true;
    //need this cos bool function must return true/false otherwise undefined
}


int find_in_line(const std::string& line, const std::string& word){
    int start=0;
    while (start + word.size() <= line.size()){
        if (matches_at(line,word,start)){
            return start;
        }
        start = start +1;
    }
    return -1;
}


std::vector<std::string> make_empty_solution(const std::vector<std::string>& grid){
    std:: string empty_row;
    for (int col=0; col<grid[0].size(); col++){
        empty_row.push_back ('#');
    }
    std:: vector <std::string> out;
    for (int row=0; row<grid.size(); row++){
        out.push_back(empty_row);
    }
    return out;
}


void write_horizontal(std::vector<std::string>& solution, int row, int start, const std::string& word){
    for (int letter =0; letter<word.size(); letter ++){
            solution [row] [start+letter] = word [letter];
    }
}


void write_vertical(std::vector<std::string>& solution, int col, int start, const std::string& word){
    for (int letter =0; letter < word.size(); letter ++){
        solution [start + letter] [col] = word [letter];
    }
}


// function find_words
// takes in input:
// - grid: the grid of letters
// - words: the words to look for
// provides in output (through the reference parameters):
// - solution: a grid of the same shape as grid, with '#' everywhere
//   except where a found word is
// - not_found: the words that are in neither any row nor any column,
//   in the same order as they appear in words
// it does not print and does not return anything
// note that this function must (meaningfully) use the functions above
// do not alter the first line (declaration) of this function
void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
   solution = make_empty_solution (grid);
   //assign it to solution which is ouput parameter
    
    for (int word_index =0; word_index<words.size(); word_index++){
        bool found_col = false;
        bool found_row = false;
        //starts as FALSE!! it should start as "not found yet"
        //I called it found, meaning "has this word been found?"
        // before searching the ans is no so it starts as false
        // bool found_col; and bool found_row; hold junk until something sets them, hence must set them to false!
        for (int col =0; col<grid[0].size(); col++){
            std::string column = extract_column(col,grid);
            int start_row = find_in_line(column,words[word_index]);
            //assign varibales to output of functions to make it simpler
            if (start_row !=-1){
                write_vertical(solution, col, start_row, words[word_index]);
                found_col = true;
                //dont write bool in front cos then a new variable will be created
            }            
        } 

        for (int row=0; row< grid.size(); row++){
            int start_col = find_in_line(grid[row], words[word_index]);
            if (start_col !=-1){
                write_horizontal(solution, row, start_col, words [word_index]);
                found_row = true;
            }
        }

        if ((!found_col) && (!found_row)){
            not_found.push_back (words[word_index]);
        }
    }
}

// this main is given: do not alter the first test
// add more tests of your own below it

int main(){

    // ---- test 1 (from the brief) ----

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found);

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

    // ---- test 2 (from the brief): two words in one row ----

    std::vector<std::string> grid2 = {
        "zapplexyzwxbotyz"
    };

    std::vector<std::string> words2 = {"bot", "apple"};
    std::vector<std::string> solution2;
    std::vector<std::string> not_found2;

    find_words(grid2, words2, solution2, not_found2);

    std::vector<std::string> expected_solution2 = {
        "#apple#####bot##"
    };

    if( (solution2 == expected_solution2) && (not_found2.size() == 0) ){
        std::cout << "test 2 passed" << std::endl;
    }
    else{
        std::cout << "test 2 failed" << std::endl;
    }

    // ---- write more tests of your own here ----
    // ideas: a word at the very end of a row, a word at the very bottom
    // of a column, a word as long as the whole row, a word not found at all,
    // a non-square grid with more rows than columns

}

