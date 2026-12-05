//
// Created by Brandon K Roller on 7/3/25.
//

#include <iostream>
#include <fstream>


int check_line(std::string line)
{
    // Iterate through the string until either a " " or a "-" is found
    for (int i = 0; i < line.length(); i++)
    {
        if (line.at(i) == ' ' or line.at(i) == '-')
            return i;
    }
    return line.length();
}


int main()
{
    std::fstream in_file;
    std::fstream out_file;
    //in_file.open("/usr/share/dict/web2a", std::ios::in);
    in_file.open("anagram.txt", std::ios::in);
    out_file.open("prompts.txt", std::ios::app);

    if(!in_file.is_open())
    {
        std::cout << "Error opening web2a" << std::endl;
        return 1;
    }
    if(!out_file.is_open())
    {
        std::cout << "Error opening prompts.txt" << std::endl;
        return 1;
    }

    std::string line;
    while (std::getline(in_file, line))
    {
        if (check_line(line) > 3)
            out_file << line << std::endl;
    }
    in_file.close();
    out_file.close();

    return 0;
}


