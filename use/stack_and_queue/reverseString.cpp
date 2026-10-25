#include <iostream>
#include <stack>
#include <string>
#include <cassert>
void reverseString(std::string& line) {
	std::stack<char> s;
	for (int i = 0; i < line.size(); i++) {
		s.push(line[i]);
	}
	for (int i = 0; i < line.size(); i++) {
		line[i] = s.top();
		s.pop();
	}
}
int main()
{
	std::string s = "Hello";
	reverseString(s);
	std::cout << s << std::endl;
	assert(s == "olleH");

	std::string b = "a";
	reverseString(b);
	assert(b == "a");

	std::string c = "";
	reverseString(c);
	assert(c == "");
}