#include <iostream>
#include <fstream>
#include <gtest/gtest.h>
#include "pacman.hpp"

#ifndef TEST_DIR
#define TEST_DIR "../tests/"
#endif

TEST(XML_TESTS, OpenFiles){
    std::ifstream is(std::string(TEST_DIR) + "xml_examples/example1.xml");
    ASSERT_TRUE(is.is_open()) << "[ERROR]: Can't open files";
}

TEST(XML_Tests, Example1){

    pacman test_pacman;

    std::ifstream is(std::string(TEST_DIR) + "xml_examples/example1.xml");

    is >> test_pacman;

    EXPECT_EQ(test_pacman.size(), 8);

    game_state gs = test_pacman.back();
    EXPECT_EQ(gs.get_size(), 8);
    EXPECT_EQ(gs.get_score(), 0);
    EXPECT_EQ(gs.get_lives(), 3);
    EXPECT_EQ(gs.get_pellets_left(), 20);
    EXPECT_EQ(gs.get_panic_countdown(), 0);

    cell_type expected[8][8] = {
        {cell_type::ghost1, cell_type::empty, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::empty, cell_type::ghost2},
        {cell_type::wall, cell_type::wall, cell_type::wall, cell_type::wall, cell_type::empty, cell_type::wall, cell_type::wall, cell_type::empty},
        {cell_type::empty, cell_type::empty, cell_type::wall, cell_type::pacman, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty},
        {cell_type::empty, cell_type::empty, cell_type::empty, cell_type::empty, cell_type::empty, cell_type::empty, cell_type::pellet, cell_type::pellet},
        {cell_type::ghost3, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::wall, cell_type::empty, cell_type::pellet},
        {cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::empty, cell_type::wall, cell_type::pellet, cell_type::ghost4},
        {cell_type::empty, cell_type::wall, cell_type::empty, cell_type::power_pellet, cell_type::empty, cell_type::wall, cell_type::wall, cell_type::empty},
        {cell_type::empty, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::empty, cell_type::empty, cell_type::empty}
    };

    for (uint32_t i=0; i<8; i++) {
        for (uint32_t j=0; j<8; j++) {
            EXPECT_EQ(gs(i, j), expected[i][j]);
        }
    }

}

TEST(XML_Tests, Example2){

    pacman test_pacman;

    std::ifstream is(std::string(TEST_DIR) + "xml_examples/example2.xml");

    is >> test_pacman;

    EXPECT_EQ(test_pacman.size(), 16);

    game_state gs = test_pacman.back();
    EXPECT_EQ(gs.get_size(), 16);
    EXPECT_EQ(gs.get_score(), 0);
    EXPECT_EQ(gs.get_lives(), 3);
    EXPECT_EQ(gs.get_pellets_left(), 0);
    EXPECT_EQ(gs.get_panic_countdown(), 0);

    for (uint32_t i=0; i<16; i++){
        for (uint32_t j=0; j<16; j++){
            EXPECT_EQ(gs(i, j), cell_type::empty);
        }
    }
}

TEST(XML_Tests, Example3){

    pacman test_pacman;

    std::ifstream is(std::string(TEST_DIR) + "xml_examples/example3.xml");

    is >> test_pacman;

    EXPECT_EQ(test_pacman.size(), 0);

    game_state gs = test_pacman.back();
    EXPECT_EQ(gs.get_size(), 0);
    EXPECT_EQ(gs.get_score(), 0);
    EXPECT_EQ(gs.get_lives(), 0);
    EXPECT_EQ(gs.get_pellets_left(), 0);
    EXPECT_EQ(gs.get_panic_countdown(), 0);
}

TEST(XML_Tests, Example4){

    pacman test_pacman;

    std::ifstream is(std::string(TEST_DIR) + "xml_examples/example4.xml");

    is >> test_pacman;

    EXPECT_EQ(test_pacman.size(), 8);

    game_state gs1 = test_pacman.front();
    EXPECT_EQ(gs1.get_size(), 8);
    EXPECT_EQ(gs1.get_score(), 0);
    EXPECT_EQ(gs1.get_lives(), 3);
    EXPECT_EQ(gs1.get_pellets_left(), 20);
    EXPECT_EQ(gs1.get_panic_countdown(), 0);

    game_state gs2 = test_pacman.back();
    EXPECT_EQ(gs2.get_size(), 8);
    EXPECT_EQ(gs2.get_score(), 10);
    EXPECT_EQ(gs2.get_lives(), 2);
    EXPECT_EQ(gs2.get_pellets_left(), 20);
    EXPECT_EQ(gs2.get_panic_countdown(), 0);

    cell_type expected1[8][8] = {
        {cell_type::ghost1, cell_type::empty, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::empty, cell_type::ghost2},
        {cell_type::wall, cell_type::wall, cell_type::wall, cell_type::wall, cell_type::empty, cell_type::wall, cell_type::wall, cell_type::empty},
        {cell_type::empty, cell_type::empty, cell_type::wall, cell_type::pacman, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty},
        {cell_type::empty, cell_type::empty, cell_type::empty, cell_type::empty, cell_type::empty, cell_type::empty, cell_type::pellet, cell_type::pellet},
        {cell_type::ghost3, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::wall, cell_type::empty, cell_type::pellet},
        {cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::empty, cell_type::wall, cell_type::pellet, cell_type::ghost4},
        {cell_type::empty, cell_type::wall, cell_type::empty, cell_type::power_pellet, cell_type::empty, cell_type::wall, cell_type::wall, cell_type::empty},
        {cell_type::empty, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::empty, cell_type::empty, cell_type::empty}
    };
    cell_type expected2[8][8] = {
        {cell_type::empty, cell_type::ghost1, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::ghost2, cell_type::empty},
        {cell_type::wall, cell_type::wall, cell_type::wall, cell_type::wall, cell_type::empty, cell_type::wall, cell_type::wall, cell_type::empty},
        {cell_type::empty, cell_type::empty, cell_type::wall, cell_type::empty, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty},
        {cell_type::empty, cell_type::empty, cell_type::empty, cell_type::pacman, cell_type::empty, cell_type::empty, cell_type::pellet, cell_type::pellet},
        {cell_type::pellet, cell_type::ghost3, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::wall, cell_type::empty, cell_type::pellet},
        {cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::empty, cell_type::wall, cell_type::ghost4, cell_type::pellet},
        {cell_type::empty, cell_type::wall, cell_type::empty, cell_type::power_pellet, cell_type::empty, cell_type::wall, cell_type::wall, cell_type::empty},
        {cell_type::empty, cell_type::pellet, cell_type::pellet, cell_type::pellet, cell_type::empty, cell_type::empty, cell_type::empty, cell_type::empty}
    };

    for (uint32_t i=0; i<8; i++) {
        for (uint32_t j=0; j<8; j++) {
            EXPECT_EQ(gs1(i, j), expected1[i][j]);
        }
    }

    for (uint32_t i=0; i<8; i++) {
        for (uint32_t j=0; j<8; j++) {
            EXPECT_EQ(gs2(i, j), expected2[i][j]);
        }
    }

}

TEST(XML_Tests, Example5){

    pacman test_pacman;

    std::ifstream is(std::string(TEST_DIR) + "xml_examples/example5.xml");

    is >> test_pacman;

    EXPECT_EQ(test_pacman.size(), 16);

    game_state gs1 = test_pacman.front();
    EXPECT_EQ(gs1.get_size(), 16);
    EXPECT_EQ(gs1.get_score(), 0);
    EXPECT_EQ(gs1.get_lives(), 3);
    EXPECT_EQ(gs1.get_pellets_left(), 0);
    EXPECT_EQ(gs1.get_panic_countdown(), 0);

    game_state gs2 = test_pacman.back();
    EXPECT_EQ(gs2.get_size(), 16);
    EXPECT_EQ(gs2.get_score(), 20);
    EXPECT_EQ(gs2.get_lives(), 2);
    EXPECT_EQ(gs2.get_pellets_left(), 0);
    EXPECT_EQ(gs2.get_panic_countdown(), 0);

    for (uint32_t i=0; i<16; i++){
        for (uint32_t j=0; j<16; j++){
            EXPECT_EQ(gs1(i, j), cell_type::empty);
        }
    }
    for (uint32_t i=0; i<16; i++){
        for (uint32_t j=0; j<16; j++){
            EXPECT_EQ(gs2(i, j), cell_type::empty);
        }
    }
}

TEST(XML_Tests, Example6){

    pacman test_pacman;

    std::ifstream is(std::string(TEST_DIR) + "xml_examples/example6.xml");

    is >> test_pacman;

    EXPECT_EQ(test_pacman.size(), 0);

    game_state gs1 = test_pacman.front();
    EXPECT_EQ(gs1.get_size(), 0);
    EXPECT_EQ(gs1.get_score(), 0);
    EXPECT_EQ(gs1.get_lives(), 0);
    EXPECT_EQ(gs1.get_pellets_left(), 0);
    EXPECT_EQ(gs1.get_panic_countdown(), 0);

    game_state gs2 = test_pacman.back();
    EXPECT_EQ(gs2.get_size(), 0);
    EXPECT_EQ(gs2.get_score(), 0);
    EXPECT_EQ(gs2.get_lives(), 0);
    EXPECT_EQ(gs2.get_pellets_left(), 0);
    EXPECT_EQ(gs2.get_panic_countdown(), 0);
}

TEST(XML_Tests, Example7){

    pacman test_pacman;

    std::ifstream is(std::string(TEST_DIR) + "xml_examples/example7.xml");

    EXPECT_THROW(is >> test_pacman, pacman_exception); // because the size of pacman is not equal to the size of game_states
}

TEST(XML_Tests, Example8){

    pacman test_pacman;

    std::ifstream is(std::string(TEST_DIR) + "xml_examples/example8.xml");

    is >> test_pacman;

    EXPECT_EQ(test_pacman.size(), 16);

    EXPECT_EQ(test_pacman.front().get_size(), 16);
    EXPECT_EQ(test_pacman.back().get_size(), 16);
}