#include <gtest/gtest.h>
#include "pacman.hpp"

class MoveTest : public ::testing::Test{
    protected:
        game_state test_game_state;
        pacman test_pacman;

        MoveTest();
        
        void SetUp() override;
};

MoveTest::MoveTest() :
    test_game_state(4), test_pacman(4) {}

void MoveTest::SetUp(){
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

TEST_F(MoveTest, EmptyHistory){
    pacman pm;

    EXPECT_THROW(pm.move(cell_type::pacman, 0, 1), pacman_exception);
}

TEST_F(MoveTest, InvalidDelta){

    EXPECT_THROW(test_pacman.move(cell_type::pacman, -1, -1), pacman_exception);
    EXPECT_THROW(test_pacman.move(cell_type::pacman, 1, 1), pacman_exception);
    EXPECT_THROW(test_pacman.move(cell_type::pacman, -1, 1), pacman_exception);
    EXPECT_THROW(test_pacman.move(cell_type::pacman, 1, -1), pacman_exception);
    EXPECT_THROW(test_pacman.move(cell_type::pacman, 0, 0), pacman_exception);

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, -1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, -1, 0));
    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, 1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 1, 0));
}

TEST_F(MoveTest, MoveWithDelta){

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, 1, 0));
    EXPECT_EQ(test_pacman.back()(1, 0), cell_type::ghost1);

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost2, 0, -1));
    EXPECT_EQ(test_pacman.back()(0, 2), cell_type::ghost2);

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost3, -1, 0));
    EXPECT_EQ(test_pacman.back()(2, 0), cell_type::ghost3);

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost4, 0, -1));
    EXPECT_EQ(test_pacman.back()(3, 2), cell_type::ghost4);

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, -1, 0));
    EXPECT_EQ(test_pacman.back()(1, 2), cell_type::pacman);
}

TEST_F(MoveTest, InvalidWho){

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, -1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, -1, 0));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost2, 0, 1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost3, 1, 0));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost4, 1, 0));

    EXPECT_THROW(test_pacman.move(cell_type::empty, 0, -1), pacman_exception);
    EXPECT_THROW(test_pacman.move(cell_type::pellet, -1, 0), pacman_exception);
    EXPECT_THROW(test_pacman.move(cell_type::power_pellet, 0, 1), pacman_exception);
    EXPECT_THROW(test_pacman.move(cell_type::wall, 1, 0), pacman_exception);
}


TEST_F(MoveTest, OutOfBoundMove){

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, -1, 0));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, 0, -1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost2, 0, 1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost2, -1, 0));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost3, 1, 0));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost3, 0, -1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost4, 1, 0));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost4, 0, 1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, 1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, 1));

    EXPECT_EQ(test_pacman.length(), 11);
    EXPECT_NE(test_pacman.front(), test_pacman.back());

    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 3));
    EXPECT_EQ(test_pacman.front()(0, 0), test_pacman.back()(0, 0));
    EXPECT_EQ(test_pacman.front()(0, 3), test_pacman.back()(0, 3));
    EXPECT_EQ(test_pacman.front()(3, 0), test_pacman.back()(3, 0));
    EXPECT_EQ(test_pacman.front()(3, 3), test_pacman.back()(3, 3));
}

TEST_F(MoveTest, Wall){
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, 0, 1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, 1, 0));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, 0, 1));
    EXPECT_EQ(cell_type::ghost1, test_pacman.back()(1, 0));

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, -1, 0));
    EXPECT_EQ(cell_type::ghost1, test_pacman.back()(0, 0));

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, -1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 1));

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, -1, 0));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 1));

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, -1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 0));

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, -1, 0));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(1, 0));

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, 1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(1, 0));

    pacman::iterator x = test_pacman.begin();
    EXPECT_EQ((*x)(0, 0), (*(++x))(0, 0));
}

TEST_F(MoveTest, PacmanToPellet){

    EXPECT_EQ(cell_type::pellet, test_pacman.back()(2, 3));
    EXPECT_EQ(test_pacman.back().get_score(), 0);
    EXPECT_EQ(test_pacman.back().get_pellets_left(), 6);

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, 1));

    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 3));
    EXPECT_EQ(test_pacman.back().get_score(), 10);
    EXPECT_EQ(test_pacman.back().get_pellets_left(), 5);
}

TEST_F(MoveTest, PacmanToPowerPellet){

    EXPECT_EQ(cell_type::power_pellet, test_pacman.back()(2, 1));
    EXPECT_EQ(test_pacman.back().get_score(), 0);
    EXPECT_EQ(test_pacman.back().get_pellets_left(), 6);

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, -1));

    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 1));
    EXPECT_EQ(test_pacman.back().get_score(), 50);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), PANIC_RESET);
    EXPECT_EQ(test_pacman.back().get_pellets_left(), 5);
}

TEST_F(MoveTest, GhostToPellets){
    EXPECT_EQ(test_pacman.back().get_score(), 0);
    EXPECT_EQ(test_pacman.back().get_pellets_left(), 6);

    EXPECT_EQ(cell_type::pellet, test_pacman.back()(1, 0));
    EXPECT_EQ(cell_type::ghost1, test_pacman.back()(0, 0));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, 1, 0));

    EXPECT_EQ(cell_type::ghost1, test_pacman.back()(1, 0));
    EXPECT_EQ(cell_type::pellet, test_pacman.back()(0, 0));

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost3, -1, 0));
    EXPECT_EQ(cell_type::ghost3, test_pacman.back()(2, 0));

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost3, -1, 0));
    EXPECT_EQ(cell_type::ghost3, test_pacman.back()(2, 0));
    EXPECT_EQ(cell_type::ghost1, test_pacman.back()(1, 0));

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, 1, 0));
    EXPECT_EQ(cell_type::ghost3, test_pacman.back()(2, 0));
    EXPECT_EQ(cell_type::ghost1, test_pacman.back()(1, 0));

    EXPECT_EQ(cell_type::power_pellet, test_pacman.back()(2, 1));
    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost3, 0, 1));
    EXPECT_EQ(cell_type::ghost3, test_pacman.back()(2, 1));
    EXPECT_EQ(cell_type::power_pellet, test_pacman.back()(2, 0));

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost1, 1, 0));
    EXPECT_EQ(cell_type::ghost1, test_pacman.back()(2, 0));
    EXPECT_EQ(cell_type::power_pellet, test_pacman.back()(1, 0));

    EXPECT_EQ(test_pacman.back().get_score(), 0);
    EXPECT_EQ(test_pacman.back().get_pellets_left(), 6);
}

TEST_F(MoveTest, PacmanToGhostNoPanic){

    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(3, 3));
    EXPECT_EQ(test_pacman.back().get_score(), 0);
    EXPECT_EQ(test_pacman.back().get_lives(), 3);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), 0);

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, 1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 3));
    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(3, 3));

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 1, 0));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 2));
    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(3, 3));

    EXPECT_EQ(test_pacman.back().get_lives(), 2);
    EXPECT_EQ(test_pacman.back().get_score(), 10);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), 0);
}

TEST_F(MoveTest, PacmanToGhostWithPanic){

    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(3, 3));
    EXPECT_EQ(test_pacman.back().get_score(), 0);
    EXPECT_EQ(test_pacman.back().get_lives(), 3);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), 0);
    EXPECT_EQ(test_pacman.back().get_pellets_left(), 6);

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, -1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 1));
    EXPECT_EQ(test_pacman.back().get_score(), 50);
    EXPECT_EQ(test_pacman.back().get_lives(), 3);
    EXPECT_EQ(test_pacman.back().get_pellets_left(), 5);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), PANIC_RESET);

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, 1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 2));
    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(3, 3));

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, 1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 3));
    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(3, 3));

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 1, 0));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 2));
    EXPECT_NE(cell_type::ghost4, test_pacman.back()(3, 3));

    EXPECT_EQ(test_pacman.back().get_lives(), 3);
    EXPECT_EQ(test_pacman.back().get_score(), 260);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), PANIC_RESET-3);
}

TEST_F(MoveTest, GhostToPacmanNoPanic){

    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(3, 3));
    EXPECT_EQ(test_pacman.back().get_score(), 0);
    EXPECT_EQ(test_pacman.back().get_lives(), 3);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), 0);

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost4, -1, 0));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 2));
    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(2, 3));

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost4, 0, -1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 2));
    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(3, 3));

    EXPECT_EQ(test_pacman.back().get_lives(), 2);
    EXPECT_EQ(test_pacman.back().get_score(), 0);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), 0);
}

TEST_F(MoveTest, GhostToPacmanWithPanic){

    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(3, 3));
    EXPECT_EQ(test_pacman.back().get_score(), 0);
    EXPECT_EQ(test_pacman.back().get_lives(), 3);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), 0);
    EXPECT_EQ(test_pacman.back().get_pellets_left(), 6);

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, 0, -1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 1));
    EXPECT_EQ(test_pacman.back().get_score(), 50);
    EXPECT_EQ(test_pacman.back().get_lives(), 3);
    EXPECT_EQ(test_pacman.back().get_pellets_left(), 5);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), PANIC_RESET);

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost4, -1, 0));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 1));
    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(2, 3));

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost4, 0, -1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 1));
    EXPECT_EQ(cell_type::ghost4, test_pacman.back()(2, 2));

    EXPECT_NO_THROW(test_pacman.move(cell_type::ghost4, 0, -1));
    EXPECT_EQ(cell_type::pacman, test_pacman.back()(2, 2));
    EXPECT_NE(cell_type::ghost4, test_pacman.back()(3, 3));

    EXPECT_EQ(test_pacman.back().get_lives(), 3);
    EXPECT_EQ(test_pacman.back().get_score(), 250);
    EXPECT_EQ(test_pacman.back().get_panic_countdown(), PANIC_RESET-3);
}

TEST_F(MoveTest, GhostsReset){

    test_game_state(0, 3) = cell_type::empty;
    test_game_state(2, 2) = cell_type::empty;

    test_game_state(0, 0) = cell_type::ghost2;
    test_game_state(1, 0) = cell_type::ghost1;
    test_game_state(2, 0) = cell_type::pacman;

    EXPECT_NO_THROW(test_pacman.move(cell_type::pacman, -1, 0));

    EXPECT_EQ(test_pacman.back()(0,0), cell_type::ghost1);
    EXPECT_EQ(test_pacman.back()(0,3), cell_type::ghost2);

}