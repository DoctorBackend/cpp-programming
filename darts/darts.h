#define SIMPLE_TEST


#include <string>

int count_darts(std::string input);

int score(const char* area);

std::string last_in(std::string area_sequence);

bool is_valid_checkout(int target, std::string area_sequence);

bool find_sequence(int target, int darts_left, std::string& sequence);

std::string find_checkout(int target, int max_darts);


