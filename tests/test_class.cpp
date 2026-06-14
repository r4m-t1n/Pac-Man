#include <gtest/gtest.h>
#include "pacman.hpp"

class ClassTest : public ::testing::Test{
    protected:
        game_state test_game_state;
        pacman test_pacman;

        ClassTest();
        
        void SetUp() override;
};

ClassTest::ClassTest() :
    test_game_state(4), test_pacman(4) {}

void ClassTest::SetUp(){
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

TEST(GameState, ConstructorEmpty){
    game_state test_gs;
    EXPECT_EQ(test_gs.get_size(), 0);
    EXPECT_EQ(test_gs.get_score(), 0);
    EXPECT_EQ(test_gs.get_lives(), 0);
    EXPECT_EQ(test_gs.get_pellets_left(), 0);
    EXPECT_EQ(test_gs.get_panic_countdown(), 0);
}

TEST(GameState, ConstructorSize){
    EXPECT_THROW(game_state test_gs(-1), pacman_exception);
    EXPECT_THROW(game_state test_gs(3), pacman_exception);
    EXPECT_THROW(game_state test_gs(7), pacman_exception);

    game_state test_gs(8);

    EXPECT_EQ(test_gs.get_size(), 8);
    EXPECT_EQ(test_gs.get_score(), 0);
    EXPECT_EQ(test_gs.get_lives(), 0);
    EXPECT_EQ(test_gs.get_pellets_left(), 0);
    EXPECT_EQ(test_gs.get_panic_countdown(), 0);

    for (int i=0; i<8; i++){
        for (int j=0; j<8; j++){
            EXPECT_EQ(test_gs(i, j), cell_type::empty);
        }
    }
}

TEST_F(ClassTest, GS_CopyConstructor){
    game_state test_gs2(test_game_state);

    EXPECT_EQ(test_gs2(0, 0), cell_type::ghost1);
    EXPECT_EQ(test_gs2(0, 1), cell_type::wall);
    EXPECT_EQ(test_gs2(1, 0), cell_type::pellet);
    EXPECT_EQ(test_gs2(1, 1), cell_type::wall);

    EXPECT_EQ(test_gs2(0, 3), cell_type::ghost2);
    EXPECT_EQ(test_gs2(0, 2), cell_type::pellet);
    EXPECT_EQ(test_gs2(1, 3), cell_type::power_pellet);
    EXPECT_EQ(test_gs2(1, 2), cell_type::pellet);

    EXPECT_EQ(test_gs2(3, 0), cell_type::ghost3);
    EXPECT_EQ(test_gs2(2, 0), cell_type::empty);
    EXPECT_EQ(test_gs2(3, 1), cell_type::empty);
    EXPECT_EQ(test_gs2(2, 1), cell_type::power_pellet);

    EXPECT_EQ(test_gs2(3, 3), cell_type::ghost4);
    EXPECT_EQ(test_gs2(3, 2), cell_type::empty);
    EXPECT_EQ(test_gs2(2, 3), cell_type::pellet);
    EXPECT_EQ(test_gs2(2, 2), cell_type::pacman);

    EXPECT_EQ(test_gs2.get_size(), 4);
    EXPECT_EQ(test_gs2.get_score(), 0);
    EXPECT_EQ(test_gs2.get_lives(), 3);
    EXPECT_EQ(test_gs2.get_pellets_left(), 6);
    EXPECT_EQ(test_gs2.get_panic_countdown(), 0);
}

TEST_F(ClassTest, GS_MoveConstructor){
    game_state test_gs2(std::move(test_game_state));

    EXPECT_THROW(test_game_state(1, 1), pacman_exception);
    EXPECT_EQ(test_game_state.get_size(), 0);
    EXPECT_EQ(test_game_state.get_score(), 0);
    EXPECT_EQ(test_game_state.get_lives(), 0);
    EXPECT_EQ(test_game_state.get_pellets_left(), 0);
    EXPECT_EQ(test_game_state.get_panic_countdown(), 0);

    EXPECT_EQ(test_gs2(0, 0), cell_type::ghost1);
    EXPECT_EQ(test_gs2(0, 1), cell_type::wall);
    EXPECT_EQ(test_gs2(1, 0), cell_type::pellet);
    EXPECT_EQ(test_gs2(1, 1), cell_type::wall);

    EXPECT_EQ(test_gs2(0, 3), cell_type::ghost2);
    EXPECT_EQ(test_gs2(0, 2), cell_type::pellet);
    EXPECT_EQ(test_gs2(1, 3), cell_type::power_pellet);
    EXPECT_EQ(test_gs2(1, 2), cell_type::pellet);

    EXPECT_EQ(test_gs2(3, 0), cell_type::ghost3);
    EXPECT_EQ(test_gs2(2, 0), cell_type::empty);
    EXPECT_EQ(test_gs2(3, 1), cell_type::empty);
    EXPECT_EQ(test_gs2(2, 1), cell_type::power_pellet);

    EXPECT_EQ(test_gs2(3, 3), cell_type::ghost4);
    EXPECT_EQ(test_gs2(3, 2), cell_type::empty);
    EXPECT_EQ(test_gs2(2, 3), cell_type::pellet);
    EXPECT_EQ(test_gs2(2, 2), cell_type::pacman);

    EXPECT_EQ(test_gs2.get_size(), 4);
    EXPECT_EQ(test_gs2.get_score(), 0);
    EXPECT_EQ(test_gs2.get_lives(), 3);
    EXPECT_EQ(test_gs2.get_pellets_left(), 6);
    EXPECT_EQ(test_gs2.get_panic_countdown(), 0);
}

TEST_F(ClassTest, GS_EqualityOperators){
    game_state test_gs2(test_game_state);
    EXPECT_TRUE(test_game_state == test_gs2);

    game_state test_gs3(std::move(test_game_state));
    EXPECT_TRUE(test_game_state != test_gs3);
}




TEST(PacMan, PC_ConstructorEmpty){
    pacman test_pc;
    EXPECT_TRUE(test_pc.empty());
    EXPECT_EQ(test_pc.size(), 0);
    EXPECT_EQ(test_pc.length(), 0);
}

TEST(PacMan, PC_ConstructorSize){
    EXPECT_THROW(pacman test_pc(-1), pacman_exception);
    EXPECT_THROW(pacman test_pc(3), pacman_exception);
    EXPECT_THROW(pacman test_pc(7), pacman_exception);

    pacman test_pc(8);

    EXPECT_TRUE(test_pc.empty());
    EXPECT_EQ(test_pc.size(), 8);
    EXPECT_EQ(test_pc.length(), 0);

    game_state test_gs(8);
    test_pc.push_back(test_gs);

    EXPECT_FALSE(test_pc.empty());
    EXPECT_EQ(test_pc.size(), 8);
    EXPECT_EQ(test_pc.length(), 1);
    EXPECT_TRUE(test_pc.front() == test_pc.back());

    for (int i=0; i<8; i++){
        for (int j=0; j<8; j++){
            EXPECT_EQ(test_pc.front()(i, j), cell_type::empty);
        }
    }
}

TEST_F(ClassTest, EmptyBackFront){
    EXPECT_NO_THROW(test_pacman.front());
    EXPECT_NO_THROW(test_pacman.back());

    pacman test_pc2;
    EXPECT_THROW(test_pc2.front(), pacman_exception);
    EXPECT_THROW(test_pc2.back(), pacman_exception);
}

TEST_F(ClassTest, PC_CopyConstructor){
    pacman test_pc2(test_pacman);

    game_state test_gs2 = test_pc2.front();

    EXPECT_EQ(test_gs2(0, 0), cell_type::ghost1);
    EXPECT_EQ(test_gs2(0, 1), cell_type::wall);
    EXPECT_EQ(test_gs2(1, 0), cell_type::pellet);
    EXPECT_EQ(test_gs2(1, 1), cell_type::wall);

    EXPECT_EQ(test_gs2(0, 3), cell_type::ghost2);
    EXPECT_EQ(test_gs2(0, 2), cell_type::pellet);
    EXPECT_EQ(test_gs2(1, 3), cell_type::power_pellet);
    EXPECT_EQ(test_gs2(1, 2), cell_type::pellet);

    EXPECT_EQ(test_gs2(3, 0), cell_type::ghost3);
    EXPECT_EQ(test_gs2(2, 0), cell_type::empty);
    EXPECT_EQ(test_gs2(3, 1), cell_type::empty);
    EXPECT_EQ(test_gs2(2, 1), cell_type::power_pellet);

    EXPECT_EQ(test_gs2(3, 3), cell_type::ghost4);
    EXPECT_EQ(test_gs2(3, 2), cell_type::empty);
    EXPECT_EQ(test_gs2(2, 3), cell_type::pellet);
    EXPECT_EQ(test_gs2(2, 2), cell_type::pacman);

    EXPECT_EQ(test_gs2.get_size(), 4);
    EXPECT_EQ(test_gs2.get_score(), 0);
    EXPECT_EQ(test_gs2.get_lives(), 3);
    EXPECT_EQ(test_gs2.get_pellets_left(), 6);
    EXPECT_EQ(test_gs2.get_panic_countdown(), 0);
}

TEST_F(ClassTest, PC_MoveConstructor){
    pacman test_pc2(std::move(test_pacman));

    EXPECT_TRUE(test_pacman.empty());

    game_state test_gs2 = test_pc2.front();

    EXPECT_EQ(test_gs2(0, 0), cell_type::ghost1);
    EXPECT_EQ(test_gs2(0, 1), cell_type::wall);
    EXPECT_EQ(test_gs2(1, 0), cell_type::pellet);
    EXPECT_EQ(test_gs2(1, 1), cell_type::wall);

    EXPECT_EQ(test_gs2(0, 3), cell_type::ghost2);
    EXPECT_EQ(test_gs2(0, 2), cell_type::pellet);
    EXPECT_EQ(test_gs2(1, 3), cell_type::power_pellet);
    EXPECT_EQ(test_gs2(1, 2), cell_type::pellet);

    EXPECT_EQ(test_gs2(3, 0), cell_type::ghost3);
    EXPECT_EQ(test_gs2(2, 0), cell_type::empty);
    EXPECT_EQ(test_gs2(3, 1), cell_type::empty);
    EXPECT_EQ(test_gs2(2, 1), cell_type::power_pellet);

    EXPECT_EQ(test_gs2(3, 3), cell_type::ghost4);
    EXPECT_EQ(test_gs2(3, 2), cell_type::empty);
    EXPECT_EQ(test_gs2(2, 3), cell_type::pellet);
    EXPECT_EQ(test_gs2(2, 2), cell_type::pacman);

    EXPECT_EQ(test_gs2.get_size(), 4);
    EXPECT_EQ(test_gs2.get_score(), 0);
    EXPECT_EQ(test_gs2.get_lives(), 3);
    EXPECT_EQ(test_gs2.get_pellets_left(), 6);
    EXPECT_EQ(test_gs2.get_panic_countdown(), 0);
}

TEST_F(ClassTest, PC_EqualityOperators){
    pacman test_pc2(test_pacman);
    EXPECT_TRUE(test_pacman == test_pc2);

    pacman test_pc3(std::move(test_pacman));
    EXPECT_TRUE(test_pacman != test_pc3);
}

TEST_F(ClassTest, PC_PushBack){
    game_state new_game_state1;
    EXPECT_THROW(test_pacman.push_back(new_game_state1), pacman_exception);

    game_state new_game_state2(8);
    EXPECT_THROW(test_pacman.push_back(new_game_state2), pacman_exception);

    game_state new_game_state3(4);
    test_pacman.push_back(new_game_state3);
    EXPECT_TRUE(test_pacman.back() == new_game_state3);
    EXPECT_EQ(test_pacman.size(), 4);
    EXPECT_EQ(test_pacman.length(), 2);
}