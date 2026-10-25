#include <iostream>
#include <queue>
#include <string>
#include <cassert>
#include <vector>
std::string hotPotato(const std::vector<std::string>& players, int k) {
	std::queue<std::string> q;
	for (int i = 0; i < players.size(); i++) {
		q.push(players[i]);
	}
	while (q.size() != 1) {
		for (int i = 0; i < k; i++) {
			std::string temp = q.front();
			q.pop();
			q.push(temp);
		}
		q.pop();
	}
	return q.front();
}
int main()
{
	std::vector<std::string> players = { "Alice", "Bob", "Charlie", "David" };
	std::cout << hotPotato(players, 7) << std::endl;

	std::vector<std::string> players1 = { "Alice", "Bob", "Charlie", "David" };
	assert(hotPotato(players1, 7) == "Charlie");
	std::vector<std::string> players2 = { "A", "B", "C" };
	assert(hotPotato(players2, 1) == "C");
	std::vector<std::string> players3 = { "Only" };
	assert(hotPotato(players3, 5) == "Only");
}