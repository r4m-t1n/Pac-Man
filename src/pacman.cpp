#include <thread>

#include "pacman.hpp"

constexpr auto CLEAR_SCREEN = "\033[2J";
constexpr auto RESET_TOP_LEFT = "\033[H";
constexpr auto RESET = "\033[0m";
constexpr auto YELLOW = "\033[38;5;226m";
constexpr auto RED = "\033[38;5;196m";
constexpr auto PINK = "\033[38;5;213m";
constexpr auto CYAN = "\033[38;5;51m";
constexpr auto ORANGE = "\033[38;5;208m";
constexpr auto BLUE = "\033[48;5;21m";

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

void game_state::print_ascii_art(std::ostream& os) const{
    for (uint32_t i=0; i<m_size+2; i++){
		os << BLUE << "   " << RESET;
	}
	os << std::endl;
    for (uint32_t i=0; i<m_size; i++){
		os << BLUE << "   " << RESET;
        for (uint32_t j=0; j<m_size; j++){
            switch((*this)(i, j)){
                case cell_type::empty:
                    os << "   ";
                    break;

                case cell_type::ghost1:
                    os << RED << " ᗣ " << RESET;
                    break;

                case cell_type::ghost2:
                    os << PINK << " ᗣ " << RESET;
                    break;

                case cell_type::ghost3:
                    os << CYAN << " ᗣ " << RESET;
                    break;

                case cell_type::ghost4:
                    os << ORANGE << " ᗣ " << RESET;
                    break;

                case cell_type::pacman:
                    os << YELLOW << " ᗧ " << RESET;
                    break;

                case cell_type::pellet:
                    os << " . ";
                    break;

                case cell_type::power_pellet:
                    os << " ● ";
                    break;

                case cell_type::wall:
                    os << BLUE << "   " << RESET;
                    break;
            }
        }
		os << BLUE << "   " << RESET << std::endl;
    }
	for (uint32_t i=0; i<m_size+2; i++){
		os << BLUE << "   " << RESET;
	}
	os <<std::endl;
}


void pacman::print_ascii_art(std::ostream& os) const{
    node* cur = m_head;
    os << CLEAR_SCREEN << RESET_TOP_LEFT;
    while (cur){
        cur->gs.print_ascii_art(os);
        os << std::endl;
        cur = cur->next;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        os << CLEAR_SCREEN << RESET_TOP_LEFT;
    }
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

game_state const& pacman::front() const{
    if (empty()){
        throw pacman_exception("[ERROR]: pacman is empty");
    }
    return m_head->gs;
}
game_state const& pacman::back() const{
    if (empty()){
        throw pacman_exception("[ERROR]: pacman is empty");
    }
    return m_tail->gs;
}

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

    if ((m_size != 0) && (m_size != gs_size))
        throw pacman_exception("[ERROR]: the size of the input game_state is not equal to the size of pacman history");

    if (gs_size != 0){
        if ((gs(gs_size/2, gs_size/2) == cell_type::wall) ||
            (gs(0, 0) == cell_type::wall) ||
            (gs(0, gs_size-1) == cell_type::wall) ||
            (gs(gs_size-1, 0) == cell_type::wall) ||
            (gs(gs_size-1, gs_size-1) == cell_type::wall))
            throw pacman_exception("[ERROR]: there is a wall in the forbidden squares");
    }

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

bool is_ghost(cell_type square){
    return  (square==cell_type::ghost1) || 
            (square==cell_type::ghost2) ||
            (square==cell_type::ghost3) ||
            (square==cell_type::ghost4);
}

void collect_pellets(game_state& gs){
    gs.set_pellets_left(
        gs.get_pellets_left()-1
    );
    gs.set_score(
        gs.get_score()+10
    );
}
void collect_power_pellets(game_state& gs){
    gs.set_pellets_left(
        gs.get_pellets_left()-1
    );
    gs.set_score(
        gs.get_score()+50
    );
    gs.set_panic_countdown(PANIC_RESET);
}

uint32_t ghosts_score_before_eat(const game_state& gs){
    uint32_t size = gs.get_size();
    uint32_t scores = 0;
    uint32_t ghosts = 0;

    for (uint32_t i=0; i<size; i++){
        for (uint32_t j=0; j<size; j++){
            if (is_ghost(gs(i, j))) ghosts++;
        }
    }
    for (uint32_t i=0; i<4-ghosts+1; i++){
        if (!scores)
            scores = 200;
        else
            scores*=2; 
    }
    return scores;
}

void reset_ghosts(game_state& gs, cell_type ghost_type,
    uint32_t row, uint32_t col){

    uint32_t size = gs.get_size();
    for (uint32_t i=0; i<size; i++){
        for (uint32_t j=0; j<size; j++){
            if (gs(i, j) == ghost_type){
                if (i==row && j==col) return;
                std::swap(gs(i, j), gs(row, col));
                return;
            }
        }
    }
}

void reset_characters(game_state& gs){
    uint32_t size = gs.get_size();

    bool ghosts[4] = {0, 0, 0, 0};

    for (uint32_t i=0; i<size; i++){
        for (uint32_t j=0; j<size; j++){
            switch (gs(i, j)){
                case cell_type::pacman:
                    gs(i, j) = cell_type::empty;
                    break;
                case cell_type::ghost1:
                    ghosts[0] = true;
                    break;
                case cell_type::ghost2:
                    ghosts[1] = true;
                    break;
                case cell_type::ghost3:
                    ghosts[2] = true;
                    break;
                case cell_type::ghost4:
                    ghosts[3] = true;
                    break;
                default:
                    break;
            }
        }
    }

    if (ghosts[0]) reset_ghosts(gs, cell_type::ghost1, 0, 0);
    if (ghosts[1]) reset_ghosts(gs, cell_type::ghost2, 0, size-1);
    if (ghosts[2]) reset_ghosts(gs, cell_type::ghost3, size-1, 0);
    if (ghosts[3]) reset_ghosts(gs, cell_type::ghost4, size-1, size-1);

    if (gs(size/2, size/2) == cell_type::pellet)
        collect_pellets(gs);
    else if (gs(size/2, size/2) == cell_type::power_pellet)
        collect_power_pellets(gs);
    gs(size/2, size/2) = cell_type::pacman;
}

void pacman::move(cell_type who, int delta_i, int delta_j){

    if (empty())
        throw pacman_exception("[ERROR]: there is no history to be updated");

    if (!(
        (delta_i == 1 && delta_j == 0) ||
        (delta_i == 0 && delta_j == 1) ||
        (delta_i == -1 && delta_j == 0) ||
        (delta_i == 0 && delta_j == -1)))
        throw pacman_exception(
            std::string("[ERROR]: invalid moves, delta_i=") +
            std::to_string(delta_i) + ", delta_j=" + std::to_string(delta_j));

    if (!(who == cell_type::pacman || is_ghost(who)))
        throw pacman_exception("[ERROR]: Invalid cell_type to move");

    game_state new_game_state = m_tail->gs;

    uint32_t i, j;
    bool found = false;
    for (i=0; i<m_size; i++){
        for (j=0; j<m_size; j++){
            if (new_game_state(i, j) == who){
                found = true;
                break;
            }
        }
        if (found) break;
    }
    if (!found)
        throw pacman_exception("[ERROR]: who is not found in the grid");

    cell_type& current_square = new_game_state(i, j);

    if ((new_game_state.get_panic_countdown()>0))
        new_game_state.set_panic_countdown(
            new_game_state.get_panic_countdown()-1
        );

    uint32_t new_i = delta_i == -1? i-1 : i + delta_i;
    uint32_t new_j = delta_j == -1? j-1 : j + delta_j;

    if ((new_i < m_size) && (new_j < m_size)){
        if (new_game_state(new_i, new_j) != cell_type::wall){
            i = new_i;
            j = new_j;
        }
    }

    cell_type& next_square = new_game_state(i, j);

    if ((is_ghost(next_square) && current_square==cell_type::pacman) ||
        (is_ghost(current_square) && next_square==cell_type::pacman) ){
        if (new_game_state.get_panic_countdown() == 0){
            uint32_t current_lives = new_game_state.get_lives();
            new_game_state.set_lives(
                current_lives == 0 ? 0 : current_lives - 1
            );
            reset_characters(new_game_state);
        } else {
            new_game_state.set_score(
                new_game_state.get_score() + ghosts_score_before_eat(new_game_state)
            );
            if (is_ghost(current_square))
                current_square = cell_type::empty;
            else if (current_square == cell_type::pacman){
                current_square = cell_type::empty;
                next_square = cell_type::pacman;
            }
        }
    }

    else if (who == cell_type::pacman){
        current_square = cell_type::empty;
        if (next_square == cell_type::pellet){
            collect_pellets(new_game_state);
        }
        else if (next_square == cell_type::power_pellet){
            collect_power_pellets(new_game_state);
        }
        next_square = who;
    }

    else if (is_ghost(who)){
        if (next_square == cell_type::pellet)
            std::swap(current_square, next_square);
        else if (next_square == cell_type::power_pellet)
            std::swap(current_square, next_square);
        else if (is_ghost(next_square))
            current_square = who;
        else{
            current_square = cell_type::empty;
            next_square = who;
        }
    }

    push_back(new_game_state);
}

void check(char given, char expected){
    if (given != expected){
        throw pacman_exception("[ERROR]: expected: '" +
            std::string(1, expected) + "' but given: '" + std::string(1, given) + "'");
    }
}

bool end_of_pacman(std::istream& is){
    char c=0;

    is>>c;

    if (c=='<'){
        c = is.peek();
        if (c == '/'){
            is.putback('<');
            return true;
        }
    }
    is.putback('<');
    return false;
}

int get_att_value(std::istream& is, std::string& name){
    name.clear();
    char ch=0;

    is >> std::ws;

    while (is.get(ch)){
        if (!(std::isalnum(ch) || ch == '_')){
            is.putback(ch);
            break;
        }
        name+=ch;
    }

    is >> ch; check(ch, '=');
    is >> ch; check(ch, '"');

    int val;
    is >> val;
    is >> ch; check(ch, '"');

    return val;
}

void get_node_type(std::istream& is, std::string& type){
    type.clear();
    char ch=0;
    is >> std::ws;

    std::string att;
    while (is.get(ch)){
        if (!std::isalnum(ch)){
            is.putback(ch);
            break;
        }
        att+=ch;
    }
    if (att != "type")
        throw pacman_exception("[ERROR]: invalid tags in xml, expected: \"type=\" but given: \"" +att+ "\"");

    is >> ch; check(ch, '=');
    is >> ch; check(ch, '"');

    is >> std::ws;
    while (is.get(ch)){
        if (!(std::isalnum(ch) || ch == '_')){
            is.putback(ch);
            break;
        }
        type+=ch;
    }
    is >> ch; check(ch, '"');
    is >> ch; check(ch, '/');
    is >> ch; check(ch, '>');
}

void validate_tag(std::istream& is, std::string& tag){
    tag.clear();
    char ch=0;
    is >> ch; check(ch, '<');
    tag += '<';
    if(is.peek()=='/'){
        is >> ch;
        tag+=ch;
    }

    while (is.get(ch) && (std::isalnum(ch) || ch == '_')){
        tag+=ch;
    }

    if (ch == '>'){
        tag += ch;
    } else if (ch == '/'){
        is >> ch; check(ch, '>');
        tag += "/>";
    } else if (ch == '>'){
        tag += '>';
    } else if (std::isspace(ch)) {
        is.putback(ch);
    } else {
        throw pacman_exception("[ERROR]: invalid tags in xml");
    }
}

void skip_node(std::istream& is){
    std::string tag;
    char ch=0;
    validate_tag(is, tag);

    if (tag == "<node"){
        while (is.get(ch)){
            if (ch == '>') break;
        }
    } else if (tag =="<node>"){
        skip_node(is);
        skip_node(is);
        skip_node(is);
        skip_node(is);
        validate_tag(is, tag);
    } else {
        throw pacman_exception("[ERROR]: invalid tags in xml, expected: \"<node\" but given: \"" +tag+ "\"");
    }
}

/*
PC => <pacman size="S"> GAMES </pacman>
GAMES => GS | GS GAMES
GS => <game_state atts> QNode_List </game_state> | <game_state zero_atts/>
QNode_List => QNode | QNode QNode QNode QNode
QNode => <node type="T"/> | <node> QNode QNode QNode QNode </node>
*/

void QNodes(std::istream& is, game_state& gs, uint32_t r, uint32_t c, uint32_t size){
    std::string tag;
    validate_tag(is, tag);

    if (tag == "<node"){
        cell_type type;
        std::string type_str;
        get_node_type(is, type_str);

        if (type_str=="empty") type = cell_type::empty;
        else if (type_str=="wall") type = cell_type::wall;
        else if (type_str=="pellet") type = cell_type::pellet;
        else if (type_str=="power_pellet") type = cell_type::power_pellet;
        else if (type_str=="pacman") type = cell_type::pacman;
        else if (type_str=="ghost1") type = cell_type::ghost1;
        else if (type_str=="ghost2") type = cell_type::ghost2;
        else if (type_str=="ghost3") type = cell_type::ghost3;
        else if (type_str=="ghost4") type = cell_type::ghost4;
        else throw pacman_exception("[ERROR]: invalid cell_type: \"" + type_str + "\"");

        for (uint32_t i=r; i<r+size; i++){
            for (uint32_t j=c; j<c+size; j++){
                gs(i, j) = type;
            }
        }
    } else if (tag == "<node>"){
        QNodes(is, gs, r, c, size/2);
        QNodes(is, gs, r, c+(size/2), size/2);
        QNodes(is, gs, r+(size/2), c, size/2);
        QNodes(is, gs, r+(size/2), c+(size/2), size/2);

        validate_tag(is, tag);
        if(tag!="</node>")
            throw pacman_exception("[ERROR]: invalid tags in xml, expected: \"</node>\" but given: \"" +tag+ "\"");
    }
}

void print_QNodes(std::ostream& os, const game_state& gs,
    uint32_t r, uint32_t c, uint32_t size,
    bool main_node, int c_spaces){

    bool same_type = true;
    cell_type type = gs(r, c);
    for (uint32_t i=r; i<r+size && same_type; i++){
        for (uint32_t j=c; j<c+size && same_type; j++){
            if (gs(i, j) != type)
                same_type = false;
        }
    }

    std::string spaces(c_spaces, '\t');

    if (same_type){
        std::string type_name;
        if (type==cell_type::empty) type_name = "empty";
        else if (type==cell_type::wall) type_name = "wall";
        else if (type==cell_type::pellet) type_name = "pellet";
        else if (type==cell_type::power_pellet) type_name = "power_pellet";
        else if (type==cell_type::pacman) type_name = "pacman";
        else if (type==cell_type::ghost1) type_name = "ghost1";
        else if (type==cell_type::ghost2) type_name = "ghost2";
        else if (type==cell_type::ghost3) type_name = "ghost3";
        else if (type==cell_type::ghost4) type_name = "ghost4";
        else throw pacman_exception("[ERROR]: invalid cell_type");
        os << spaces << "<node type=\"" << type_name << "\"/>" << std::endl;
    } else {
        if (!main_node){
            os << spaces << "<node>" << std::endl;
            c_spaces++;
        }
        print_QNodes(os, gs, r, c, size/2, false, c_spaces);
        print_QNodes(os, gs, r, c+(size/2), size/2, false, c_spaces);
        print_QNodes(os, gs, r+(size/2), c, size/2, false, c_spaces);
        print_QNodes(os, gs, r+(size/2), c+(size/2), size/2, false, c_spaces);
        if (!main_node){
            os << spaces << "</node>" << std::endl;
            c_spaces--;
        }
    }
}

std::istream& operator>>(std::istream& is, game_state& gs){
    std::string tag;
    std::string att;
    char c=0;
    validate_tag(is, tag);

    if (tag != "<game_state")
        throw pacman_exception("[ERROR]: invalid tags in xml, expected: \"<game_state\" but given: \"" +tag+ "\"");

    for (int i=0; i<5; i++){
        att.clear();
        int val = get_att_value(is, att);

        if (att == "score")
            gs.set_score(val);
        else if (att == "lives")
            gs.set_lives(val);
        else if (att == "size")
            gs.set_size(val);
        else if (att == "pellets_left")
            gs.set_pellets_left(val);
        else if (att == "panic_countdown")
            gs.set_panic_countdown(val);
        else
            throw pacman_exception("[ERROR]: invalid attributes in xml: \"" +att+ "\"");
    }

    is >> c;
    if (c == '/' && is.peek()=='>'){
        is >> c;
        return is;
    }
    
    check(c, '>');

    std::streampos start = is.tellg();
    skip_node(is);

    validate_tag(is, tag);
    is.clear();
    is.seekg(start);

    if (tag == "</game_state>"){
        QNodes(is, gs, 0, 0, gs.get_size());
    } else {
        uint32_t size = gs.get_size()/2;
        QNodes(is, gs, 0, 0, size);
        QNodes(is, gs, 0, size, size);
        QNodes(is, gs, size, 0, size);
        QNodes(is, gs, size, size, size);
    }

    validate_tag(is, tag);
    if (tag != "</game_state>" && tag != "/>")
        throw pacman_exception("[ERROR]: invalid tags in xml, expected: \"</game_state>\" or \"/>\" but given: \"" +tag+ "\"");

    return is;
}

std::istream& operator>>(std::istream& is, pacman& g){
    std::string s;
    char c=0;

    is >> s;

    if (s!="<pacman")
        throw pacman_exception("[ERROR]: invalid tags in xml, expected: \"<pacman\" but given: \"" +s+ "\"");
    
    s.clear();
    std::getline(is>>std::ws, s, '"');
    if (s != "size="){
        throw pacman_exception("[ERROR]: invalid attributes in xml, expected: \"size=\" but given: \"" +s+ "\"");
    }

    uint32_t size=0;
    is >> size;
    is >> c; check (c, '"');
    is >> c; check (c, '>');

    g = pacman(size);

    while (!end_of_pacman(is)){
        game_state gs;
        is >> gs;
        if ((size != 0) && (size != gs.get_size()))
            throw pacman_exception("[ERROR]: the size of the input game_state is not equal to the size of pacman history");
        g.push_back(gs);
    }
    is >> s;
    if (s!="</pacman>")
        throw pacman_exception("[ERROR]: invalid tags in xml, expected: \"</pacman>\" but given: \"" +s+ "\"");

    return is;
}

std::ostream& operator<<(std::ostream& os, game_state const& gs){
    if (!gs.get_score() && !gs.get_lives() && !gs.get_size() &&
        !gs.get_pellets_left() && !gs.get_panic_countdown()){
        return os << "\t<game_state score=\"0\" lives=\"0\" size=\"0\" pellets_left=\"0\" panic_countdown=\"0\"/>"
            << std::endl;
    }
    os << "\t<game_state score=\"" << gs.get_score() <<
        "\" lives=\"" << gs.get_lives() <<
        "\" size=\"" << gs .get_size() << "\" pellets_left=\"" << gs.get_pellets_left() <<
        "\" panic_countdown=\"" << gs.get_panic_countdown() << "\">" <<
        std::endl;

    print_QNodes(os, gs, 0, 0, gs.get_size(), true, 2);

    os << "\t</game_state>" << std::endl;

    return os;
}

std::ostream& operator<<(std::ostream& os, pacman const& g){
    os << "<pacman size=\"" << g.size() << "\">" << std::endl;
    for (auto& gs: g){
        os << gs;
    }
    os << "</pacman>";

    return os;
}