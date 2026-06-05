#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <gtest/gtest.h>
#include "pacman.hpp"

#ifndef TEST_DIR
#define TEST_DIR "../tests/"
#endif

std::string normalize(const std::string& s){
    std::string r;
    bool in = false;
    for(char c : s){
        if(c == '<') in = true;
        if(!in && (isspace(c))) continue;
        r += c;
        if(c == '>') in = false;
    }
    return r;
}

std::string get_string(const std::string& path){
    std::ifstream is(path);
    if(!is.is_open()) return "";
    std::string s((std::istreambuf_iterator<char>(is)), std::istreambuf_iterator<char>());
    return normalize(s);
}

TEST(Print_Tests, Example1){
    pacman p;
    std::string path = std::string(TEST_DIR) + "xml_examples/example1.xml";
    std::ifstream is(path);
    is >> p;
    std::ostringstream os;
    os << p;
    EXPECT_EQ(normalize(os.str()), get_string(path));
}

TEST(Print_Tests, Example2){
    pacman p;
    std::string path = std::string(TEST_DIR) + "xml_examples/example2.xml";
    std::ifstream is(path);
    is >> p;
    std::ostringstream os;
    os << p;
    EXPECT_EQ(normalize(os.str()), get_string(path));
}

TEST(Print_Tests, Example3){
    pacman p;
    std::string path = std::string(TEST_DIR) + "xml_examples/example3.xml";
    std::ifstream is(path);
    is >> p;
    std::ostringstream os;
    os << p;
    EXPECT_EQ(normalize(os.str()), get_string(path));
}

TEST(Print_Tests, Example4){
    pacman p;
    std::string path = std::string(TEST_DIR) + "xml_examples/example4.xml";
    std::ifstream is(path);
    is >> p;
    std::ostringstream os;
    os << p;
    EXPECT_EQ(normalize(os.str()), get_string(path));
}

TEST(Print_Tests, Example5){
    pacman p;
    std::string path = std::string(TEST_DIR) + "xml_examples/example5.xml";
    std::ifstream is(path);
    is >> p;
    std::ostringstream os;
    os << p;
    EXPECT_EQ(normalize(os.str()), get_string(path));
}

TEST(Print_Tests, Example6){
    pacman p;
    std::string path = std::string(TEST_DIR) + "xml_examples/example6.xml";
    std::ifstream is(path);
    is >> p;
    std::ostringstream os;
    os << p;
    EXPECT_EQ(normalize(os.str()), get_string(path));
}

TEST(Print_Tests, Example7){
    pacman p;
    std::string f = std::string(TEST_DIR) + "xml_examples/example7.xml";
    std::ifstream is(f);
    EXPECT_THROW(is >> p, pacman_exception);
}

TEST(Print_Tests, Example8){
    pacman p;
    std::string path = std::string(TEST_DIR) + "xml_examples/example8.xml";
    std::ifstream is(path);
    is >> p;
    std::ostringstream os;
    os << p;
    EXPECT_EQ(normalize(os.str()).substr(0, 16), "<pacman size=\"16");
}