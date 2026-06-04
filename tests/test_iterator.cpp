#include <gtest/gtest.h>
#include "pacman.hpp"

class IteratorTest : public ::testing::Test{
    protected:
        game_state test_game_state;
        pacman test_pacman;

        IteratorTest();
        
        void SetUp() override;
};

IteratorTest::IteratorTest() :
    test_game_state(4), test_pacman(4) {}

void IteratorTest::SetUp(){
    test_game_state(0, 0) = cell_type::ghost1;
    test_game_state(0, 1) = cell_type::wall;
    test_game_state(1, 0) = cell_type::pellet;
    test_game_state(1, 1) = cell_type::wall;

    test_game_state(0, 3) = cell_type::ghost2;
    test_game_state(0, 2) = cell_type::pellet;
    test_game_state(1, 3) = cell_type::power_pellet;
    test_game_state(1, 2) = cell_type::pellet;

    test_game_state(3, 0) = cell_type::ghost3;
    test_game_state(2, 0) = cell_type::empty;
    test_game_state(3, 1) = cell_type::empty;
    test_game_state(2, 1) = cell_type::power_pellet;

    test_game_state(3, 3) = cell_type::ghost4;
    test_game_state(3, 2) = cell_type::empty;
    test_game_state(2, 3) = cell_type::pellet;
    test_game_state(2, 2) = cell_type::pacman;

    test_game_state.set_pellets_left(6);
    test_game_state.set_lives(3);

    test_pacman.push_back(test_game_state);
}

TEST_F(IteratorTest, PPOperator){
    pacman::iterator x = test_pacman.begin();
    EXPECT_EQ(++x, test_pacman.end());
}

TEST_F(IteratorTest, OperatorPP){
    pacman::iterator x = test_pacman.begin();
    EXPECT_EQ((*x), test_game_state);
    x++;
    EXPECT_EQ(x, test_pacman.end());
}

TEST_F(IteratorTest, OperatorArrow){
    game_state gs(4);
    test_pacman.push_back(gs);
    
    pacman::iterator x = test_pacman.begin();
    EXPECT_EQ((x.operator->())->operator()(0, 3), cell_type::ghost2);
    EXPECT_EQ(x->get_size(), 4);
    x++;
    EXPECT_EQ((x.operator->())->operator()(0, 3), cell_type::empty);

}

TEST_F(IteratorTest, OperatorPointer){
    game_state gs(4);
    test_pacman.push_back(gs);

    pacman::iterator x = test_pacman.begin();
    EXPECT_EQ((*x)(0, 3), cell_type::ghost2);
    x++;
    EXPECT_EQ((*x)(0, 3), cell_type::empty);
}

TEST_F(IteratorTest, EqualityOperators){
    game_state gs(4);
    test_pacman.push_back(gs);

    pacman::iterator x = test_pacman.begin();
    EXPECT_TRUE((*x) == test_game_state);
    x++;
    EXPECT_TRUE((*x) == gs);
    EXPECT_TRUE((*x) != test_game_state);
}

TEST_F(IteratorTest, EqualityOperatorsBegin){
    game_state gs(4);
    test_pacman.push_back(gs);

    pacman::iterator x = test_pacman.begin();
    pacman::iterator y = test_pacman.begin();

    EXPECT_TRUE(x == y);
    x++;
    EXPECT_TRUE(x != y);
    y++;
    EXPECT_TRUE(x == y);
}

TEST_F(IteratorTest, RangeBasedFor){
    game_state gs(4);
    test_pacman.push_back(gs);

    pacman::iterator x = test_pacman.begin();
    EXPECT_TRUE((*x) == test_game_state);
    x++;
    EXPECT_TRUE((*x) == gs);
    EXPECT_TRUE((*x) != test_game_state);

    int c=0;
    for (auto x: test_pacman){
        EXPECT_TRUE(
            x == test_game_state ||
            x == gs);
        c++;
    }
    EXPECT_EQ(c, 2);

    auto it = test_pacman.begin();
    for (; it != test_pacman.end(); it++){
    }
    EXPECT_EQ(it, test_pacman.end());
}

TEST_F(IteratorTest, RangeBasedForConst){
    const pacman& const_pc = test_pacman;

    game_state gs(4);

    pacman::const_iterator x = const_pc.begin();
    EXPECT_TRUE((*x) == test_game_state);

    EXPECT_TRUE((*x) != gs);

    int c=0;
    for (auto x: const_pc){
        EXPECT_TRUE(x == test_game_state);
        c++;
    }
    EXPECT_EQ(c, 1);

    auto it = const_pc.begin();
    for (; it != const_pc.end(); it++){
    }
    EXPECT_EQ(it, const_pc.end());
}


TEST_F(IteratorTest, EmptyRangeBasedFor){
    pacman pacman1;

    int c=0;
    for (auto x: pacman1){
        c++;
    }
    EXPECT_EQ(c, 0);

    auto it = pacman1.begin();
    for (; it != pacman1.end(); it++){
    }
    EXPECT_EQ(it, pacman1.end());
}
