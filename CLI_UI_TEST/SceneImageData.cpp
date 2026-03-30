#include <string>
#include <vector>


class SceneImageData {

public:
	static std::vector<std::string> squid() {
		std::vector<std::string> data;
		data.push_back(R"(      / \)");
		data.push_back(R"(     /   \)");
		data.push_back(R"(           )");
		data.push_back(R"(    |     |)");
		data.push_back(R"(    | (O) |)");
		data.push_back(R"(    |     |)");
		data.push_back(R"(   /  / \  \)");
		data.push_back(R"(  /  /   \  \)");
		data.push_back(R"(               )");
		data.push_back(R"(  |  |   |  |)");
		data.push_back(R"(  ^  ^   ^  ^)");
		return data;
	}

};