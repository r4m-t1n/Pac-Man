#include "../include/pacman.hpp"


game_state::game_state() : 
    m_size(0), m_score(0), m_lives(0), m_pellets_left(0),
    m_panic_countdown(0), m_grid(nullptr) {}

game_state::game_state(uint32_t s) : game_state() {
    if (s!=0){
        if ((( (s & (s-1) )==0) && (s >= 4)) ){ // I learned this "AND trick" in computer-architectures course :D
            set_size(s);
        }
        else 
            throw pacman_exception("[ERROR]: the entered size is not a positive power of 2 (greater than 4)");
    }
}

game_state::game_state(game_state const& rhs):
    game_state() {
    *this = rhs;
}

game_state::game_state(game_state&& rhs):
    game_state() {
    *this = std::move(rhs);
}

game_state& game_state::operator=(game_state const& rhs){
    if (this != &rhs){
        if (m_grid){
            for (uint32_t i=0; i<m_size; i++){
                delete[] m_grid[i];
            }
            delete[] m_grid;
        }

        m_size = rhs.m_size;
        m_score = rhs.m_score;
        m_lives = rhs.m_lives;
        m_pellets_left = rhs.m_pellets_left;
        m_panic_countdown = rhs.m_panic_countdown;
        if (m_size == 0)
            m_grid = nullptr;
        else {
            m_grid = new cell_type*[m_size];
            for (uint32_t i=0; i<m_size; i++){
                m_grid[i] = new cell_type[m_size];
                for (uint32_t j=0; j<m_size; j++){
                    m_grid[i][j] = rhs.m_grid[i][j];
                }
            }
        }
    }

    return *this;
}

game_state& game_state::operator=(game_state&& rhs){
    if (this != &rhs){
        if (m_grid){
            for (uint32_t i=0; i<m_size; i++){
                delete[] m_grid[i];
            }
            delete[] m_grid;
        }

        m_size = rhs.m_size;
        m_score = rhs.m_score;
        m_lives = rhs.m_lives;
        m_pellets_left = rhs.m_pellets_left;
        m_panic_countdown = rhs.m_panic_countdown;
        m_grid = rhs.m_grid;

        rhs.m_size = 0;
        rhs.m_score = 0;
        rhs.m_lives = 0;
        rhs.m_pellets_left = 0;
        rhs.m_panic_countdown = 0;
        rhs.m_grid = nullptr;
    }

    return *this;
}

game_state::~game_state(){
    if (m_grid){
        for (uint32_t i=0; i<m_size; i++){
            delete[] m_grid[i];
        }
        delete[] m_grid;
    }
}

uint32_t game_state::get_size() const{return m_size;}
uint32_t game_state::get_score() const{return m_score;}
uint32_t game_state::get_lives() const{return m_lives;}
uint32_t game_state::get_pellets_left() const{return m_pellets_left;}
uint32_t game_state::get_panic_countdown() const{return m_panic_countdown;}
bool game_state::win() const{return m_pellets_left==0;}

void game_state::set_size(uint32_t s){
    if (m_grid)
        throw pacman_exception("[ERROR]: set_size() is called on a non-empty game_state");
    
    else if (!(s==0 || (( (s & (s-1) )==0) && (s >= 4))) )
        throw pacman_exception("[ERROR]: the entered size is not a positive power of 2 (greater than 4)");

    m_size = s;
    if (s==0)
        m_grid = nullptr;
    else {
        m_grid = new cell_type*[s];
        for (uint32_t i=0; i<s; i++){
            m_grid[i] = new cell_type[s];
            for (uint32_t j=0; j<s; j++){
                m_grid[i][j] = cell_type::empty;
            }
        }
    }
}
void game_state::set_score(uint32_t score){m_score = score;}
void game_state::set_lives(uint32_t lives){m_lives = lives;}
void game_state::set_pellets_left(uint32_t pellets_left){m_pellets_left=pellets_left;}
void game_state::set_panic_countdown(uint32_t panic_countdown){m_panic_countdown=panic_countdown;}

cell_type& game_state::operator()(uint32_t i, uint32_t j){
    if (i >= m_size)
        throw pacman_exception(
            "[ERROR]: the accesed row is not in the range of the grid, current size of rows  is " +
            std::to_string(m_size));
    if (j >= m_size)
        throw pacman_exception(
            "[ERROR]: the accesed column is not in the range of the grid, current size of columns  is " +
            std::to_string(m_size));

    return m_grid[i][j];
}
cell_type game_state::operator()(uint32_t i, uint32_t j) const{
    if (i >= m_size)
        throw pacman_exception(
            "[ERROR]: the accesed row is not in the range of the grid, current size of rows  is " +
            std::to_string(m_size));
    if (j >= m_size)
        throw pacman_exception(
            "[ERROR]: the accesed column is not in the range of the grid, current size of columns  is " +
            std::to_string(m_size));

    return m_grid[i][j];
}

bool game_state::operator==(game_state const& rhs) const{
    if ((m_size != rhs.m_size) ||
        (m_score != rhs.m_score) ||
        (m_lives != rhs.m_lives) ||
        (m_pellets_left != rhs.m_pellets_left) ||
        (m_panic_countdown != rhs.m_panic_countdown))
        return false;

    for (uint32_t i=0; i<m_size; i++){
        for (uint32_t j=0; j<m_size; j++){
            if (m_grid[i][j] != rhs.m_grid[i][j])
                return false;
        }
    }
    return true;
}
bool game_state::operator!=(game_state const& rhs) const{
    return !(*this == rhs);
}










pacman::pacman() :
    m_size(0), m_length(0), m_head(nullptr), m_tail(nullptr) {}

pacman::pacman(uint32_t size): pacman() {
    if (size==0 || (( (size & (size-1) )==0) && (size >= 4)) )
        m_size = size;
    else 
        throw pacman_exception("[ERROR]: the entered size is not a positive power of 2 (greater than 4)");
}

pacman::pacman(pacman const& rhs):
    pacman() {
    *this = rhs;
}


pacman::pacman(pacman&& rhs):
    pacman(){
    *this = std::move(rhs);
}


pacman& pacman::operator=(pacman const& rhs){
    if (this != &rhs){
        if (m_head){
            while (m_head){
                node* tmp = m_head;
                m_head = m_head->next;
                delete tmp;
            }
            m_tail = nullptr;
        }

        m_size = rhs.m_size;
        m_length = rhs.m_length;

        if (rhs.m_length == 0)
            m_head = m_tail = nullptr;
        else {
            m_head = new node{rhs.m_head->gs, nullptr};

            node* curr = m_head;
            node* curr_other = rhs.m_head->next;

            while (curr_other){
                node* new_node = new node{curr_other->gs, nullptr};

                curr->next = new_node;
                curr = curr->next;

                curr_other = curr_other->next;
            }
            m_tail = curr;
        }
    }

    return *this;
}


pacman& pacman::operator=(pacman&& rhs){
    if (this != &rhs){
        if (m_head){
            while (m_head){
                node* tmp = m_head;
                m_head = m_head->next;
                delete tmp;
            }
            m_tail = nullptr;
        }

        m_size = rhs.m_size;
        m_length = rhs.m_length;
        m_head = rhs.m_head;
        m_tail = rhs.m_tail;

        rhs.m_size = 0;
        rhs.m_length = 0;
        rhs.m_head = nullptr;
        rhs.m_tail = nullptr;
    }

    return *this;
}


pacman::~pacman(){
    while (m_head){
        node* tmp = m_head;
        m_head = m_head->next;
        delete tmp;
    }
}

uint32_t pacman::size() const{return m_size;}
uint32_t pacman::length() const{return m_length;}
bool pacman::empty() const{return m_length==0;}

game_state const& pacman::front() const{return m_head->gs;}
game_state const& pacman::back() const{return m_tail->gs;}

bool pacman::operator==(pacman const& rhs) const{
    if ((m_size != rhs.m_size) ||
        (m_length != rhs.m_length))
        return false;
    
    node* curr = m_head;
    node* curr_other = rhs.m_head;

    while (curr){
        if (curr->gs != curr_other->gs)
            return false;
        curr = curr->next;
        curr_other = curr_other->next;
    }
    return true;
}
bool pacman::operator!=(pacman const& rhs) const{
    return !(*this == rhs);
}

pacman::iterator::iterator(node* ptr): m_ptr(ptr) {}

typename pacman::iterator::reference
pacman::iterator::operator*(){
    return m_ptr->gs;
}
typename pacman::iterator::pointer
pacman::iterator::operator->(){
    return &(m_ptr->gs);
}
pacman::iterator&
pacman::iterator::operator++(){
    m_ptr = m_ptr->next;
    return *this;
}
pacman::iterator
pacman::iterator::operator++(int){
    iterator tmp = *this;
    m_ptr = m_ptr->next;
    return tmp;
}
bool pacman::iterator::operator==(iterator const& rhs) const{
    return m_ptr == rhs.m_ptr;
}
bool pacman::iterator::operator!=(iterator const& rhs) const{
    return m_ptr != rhs.m_ptr;
}

pacman::const_iterator::const_iterator(node const* ptr): m_ptr(ptr) {}
typename pacman::const_iterator::reference
pacman::const_iterator::operator*() const{
    return m_ptr->gs;
}
typename pacman::const_iterator::pointer
pacman::const_iterator::operator->() const{
    return &(m_ptr->gs);
}
pacman::const_iterator&
pacman::const_iterator::operator++(){
    m_ptr = m_ptr->next;
    return *this;
}
pacman::const_iterator
pacman::const_iterator::operator++(int){
    const_iterator tmp = *this;
    m_ptr = m_ptr->next;
    return tmp;
}
bool pacman::const_iterator::operator==(const_iterator const& rhs) const{
    return m_ptr == rhs.m_ptr;
}
bool pacman::const_iterator::operator!=(const_iterator const& rhs) const{
    return m_ptr != rhs.m_ptr;
}

pacman::iterator pacman::begin(){
    return iterator(m_head);
}
pacman::iterator pacman::end(){
    return nullptr;
}
pacman::const_iterator pacman::begin() const{
    return const_iterator(m_head);
}
pacman::const_iterator pacman::end() const{
    return nullptr;
}

void pacman::push_back(game_state const& gs){

    uint32_t gs_size = gs.get_size();

    if ((gs(gs_size/2, gs_size/2) == cell_type::wall) ||
        (gs(0, 0) == cell_type::wall) ||
        (gs(0, gs_size-1) == cell_type::wall) ||
        (gs(gs_size-1, 0) == cell_type::wall) ||
        (gs(gs_size-1, gs_size-1) == cell_type::wall))
        throw pacman_exception("[ERROR]: there is a wall in the forbidden squares");

    if ((m_size != 0) && (m_size != gs_size))
        throw pacman_exception("[ERROR]: the size of the input game_state is not equal to the size of pacman history");

    node* new_node = new node{gs, nullptr};
    if (!m_head){
        m_head = m_tail = new_node;
        m_size = gs_size;
    } else {
        m_tail->next = new_node;
        m_tail = m_tail->next;
    }

    m_length++;
}