#include <iostream>
#include <string>
#include <vector>

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){  
    solution.clear();
    not_found.clear();

    for(int rowcounter =0; rowcounter<grid.size(); rowcounter++){
        solution.push_back(std::string(grid[rowcounter].size(),'#'));
    }

    for(int counter = 0; counter<words.size(); counter++){
        bool found = false;

        for(int rowcounter=0; rowcounter<grid.size() && !found; rowcounter++){
            for(int columncounter=0; columncounter<grid[rowcounter].size() && !found; columncounter++){
                bool horizontal_match = false;
                bool vertical_match = false;
                    
                if(words[counter].size()<=grid[rowcounter].size()-columncounter){
                    horizontal_match = true;
                    for(int letter_counter =0; letter_counter<words[counter].size() && horizontal_match; letter_counter++){
                        if (grid[rowcounter][columncounter+letter_counter] != words[counter][letter_counter]){
                            horizontal_match = false;
                        }
                    }
                }

                if(words[counter].size()<=grid.size()-rowcounter){
                    vertical_match = true;
                    for(int letter_counter =0; letter_counter<words[counter].size() && vertical_match; letter_counter++){
                        if (grid[rowcounter+letter_counter][columncounter] != words[counter][letter_counter]){
                            vertical_match = false;
                        }
                    }
                }

                found = horizontal_match||vertical_match;
                    
                if(horizontal_match){
                    for(int letter_counter =0; letter_counter<words[counter].size(); letter_counter++){
                        solution[rowcounter][columncounter+letter_counter]=grid[rowcounter][columncounter+letter_counter];
                    }
                }
                else if(vertical_match){
                    for(int letter_counter=0; letter_counter<words[counter].size(); letter_counter++){
                        solution[rowcounter + letter_counter][columncounter]=grid[rowcounter+letter_counter][columncounter];
                    }
                }
            }
        }

        if(!found){
            not_found.push_back(words[counter]);
        }
    }
}

int main(){
    {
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
    
        std::vector<std::string> expected_solution = 
        {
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
    }
    {
        std::vector<std::string> grid = {
            "zapplexyzwxbotyz"
        };

        std::vector<std::string> words = {"bot", "apple"};
        std::vector<std::string> solution;
        std::vector<std::string> not_found;

        find_words(grid, words, solution, not_found); 

        std::vector<std::string> expected_solution = {
        "#apple#####bot##"
        };

        if(solution == expected_solution && not_found.empty()){
            std::cout << "test passed" << std::endl;
        }
        else{
            std::cout << "test failed" << std::endl;
        }
    }
    {
        std::vector<std::string> grid = {"a", "b", "c"};
        std::vector<std::string> words = {"abc", "xyz"};
        std::vector<std::string> solution;
        std::vector<std::string> not_found;

        find_words(grid, words, solution, not_found);

        std::vector<std::string> expected_solution = {"a", "b", "c"};
        std::vector<std::string> expected_not_found = {"xyz"};

        if(solution == expected_solution && not_found==expected_not_found){
            std::cout << "test passed\n";
        }
        else{
            std::cout << "test failed\n";
        }
    }
}
