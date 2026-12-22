#include "obj_loader.hpp"
#include "loader.hpp"

#include <cstddef>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

static void split_line(std::vector<std::string_view>& split_line, std::string_view line, const char* split_char) {
	split_line.clear();
	std::size_t begin_ptr = 0;
	std::size_t end_ptr = 0;

	for (char c: line) {
		if (c == *split_char) {
			split_line.push_back(line.substr(begin_ptr, end_ptr - begin_ptr));
			begin_ptr = end_ptr + 1;
		}
		end_ptr++;
	}

	split_line.push_back(line.substr(begin_ptr, line.length() - begin_ptr));
}

template <typename T>
static T parse(std::string_view text) {
	T value;
	auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);

	if (ec != std::errc{} || ptr != text.data() + text.size())
		throw std::runtime_error("Invalid float conversion");

	return value;
}

Model loader::load_obj_model(const std::string& path) {
	std::ifstream stream(path);
	if (!stream.is_open())
		throw std::runtime_error("Failed to open file: " + path);
	std::stringstream buffer;
	buffer << stream.rdbuf();
	std::string_view contents = buffer.view();

	std::vector<GLfloat> vertices;
	std::vector<GLfloat> textures;
	std::vector<GLfloat> normals;
	std::vector<GLint> indices;

	std::vector<GLfloat> unordered_textures;
	std::vector<GLfloat> unordered_normals;

	std::vector<std::string_view> line_tokens;

	std::array<std::vector<std::string_view>, 3> triangle_vertices;

	bool done_with_vertices = false;

	while (!contents.empty()) {
		std::size_t new_line = contents.find("\n");
		std::string_view line = contents.substr(0, new_line);
		
		split_line(line_tokens, line, " ");

		if (!done_with_vertices) {
			if (line_tokens.at(0) == "v") {
				for (std::size_t i = 0; i < 3; i++) {
					vertices.push_back(parse<GLfloat>(line_tokens.at(i + 1)));
				}
			}
			else if (line_tokens.at(0) == "vt") {
				for (std::size_t i = 0; i < 2; i++) {
					unordered_textures.push_back(parse<GLfloat>(line_tokens.at(i + 1)));
				}
			}
			else if (line_tokens.at(0) == "vn") {
				for (std::size_t i = 0; i < 3; i++) {
					unordered_normals.push_back(parse<GLfloat>(line_tokens.at(i + 1)));
				}
			}
			else if (line_tokens.at(0) == "f") {
				normals.resize(unordered_normals.size());
				textures.resize(unordered_textures.size());
				done_with_vertices = true;
			}
		}
		else {
			if (line_tokens.at(0) != "f")
				goto end_of_loop;

			for (std::size_t i = 0; i < 3; i++) {
				auto& vertex = triangle_vertices[i];
				split_line(vertex, line_tokens.at(i + 1), "/");
				GLint index = parse<int>(vertex.at(0)) - 1;
				indices.push_back(index);

				GLint texture_index = parse<GLint>(vertex.at(1)) - 1;
				if (vertex.at(1) != "") 
					for (std::size_t j = 0; j < 2; j++)
						textures[index * 2 + j] = unordered_textures.at(texture_index * 2 + j);

				GLint normal_index = parse<GLint>(vertex.at(2)) - 1;
				if (vertex.at(2) != "") 
					for (std::size_t j = 0; j < 3; j++)
						normals[index * 3 + j] = unordered_normals.at(normal_index * 3 + j);
			}
		}

end_of_loop:
		if (new_line == std::string_view::npos)
			break;

		contents.remove_prefix(new_line + 1);
	}

	return generate_model(vertices, textures, normals, indices);
}

