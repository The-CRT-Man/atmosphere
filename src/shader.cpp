#include "shader.hpp"

#include <iostream>
#include <fstream>
#include <sstream>

#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>
#include <print>

#include "utils.hpp"

Shader::~Shader() {
	glDeleteShader(shader_ptr);
}

void Shader::load_from_file(std::string_view path, ShaderType shader_type) {
	std::string source = load_source_from_file(path);
	source = parse_includes(source);
	load_from_source(std::string(path), source, shader_type);
}

void Shader::load_from_source(const std::string& identifier, const std::string& source, ShaderType shader_type) {
	const char* source_cstr = source.c_str();

	shader_ptr = glCreateShader(static_cast<GLenum>(shader_type));
	glShaderSource(shader_ptr, 1, &source_cstr, NULL);
	glCompileShader(shader_ptr);

	GLint success;
	GLchar info_log[512];
	glGetShaderiv(shader_ptr, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(shader_ptr, 512, NULL, info_log);
		std::cerr << "Failed to compile shader: " + identifier + "\n" + std::string(info_log);
		throw std::runtime_error("Failed to compile shader: " + identifier + "\n" + std::string(info_log));
	}
}

GLuint Shader::get_shader_ptr() const {
	return shader_ptr;
}

std::string Shader::parse_includes(std::string_view source) {
	std::vector<std::string_view> source_lines;
	std::vector<std::string_view> tokens;
	std::vector<std::string> include_sources;

	utils::split_line(source_lines, source, "\n");
	for (std::size_t i = 0; i < source_lines.size(); i++) {
		auto line = source_lines.at(i);
		if (line.starts_with("#include")) {
			utils::split_line(tokens, line, "\"");
			std::string include_source = load_source_from_file(tokens.at(1));
			source_lines[i] = include_source;
			include_sources.push_back(std::move(include_source));
		}
	}
	std::string final_source = "";
	for (auto source : source_lines) {
		final_source.append(source);
		final_source.append("\n");
	}

	return final_source;
}

std::string Shader::load_source_from_file(std::string_view path) {
	std::string path_string = std::string(path);
	std::ifstream stream(path_string);
	if (!stream.is_open())
		throw std::runtime_error("Failed to open file: " + path_string);
	std::stringstream buffer;
	buffer << stream.rdbuf();
	return buffer.str();
}

ShaderProgram::ShaderProgram(std::string_view vertex_shader_path, std::string_view fragment_shader_path) {
	Shader vertex_shader;
	Shader fragment_shader;

	vertex_shader.load_from_file(vertex_shader_path, ShaderType::Vertex);
	fragment_shader.load_from_file(fragment_shader_path, ShaderType::Fragment);

	load(vertex_shader, fragment_shader);
}

ShaderProgram::ShaderProgram(const Shader& vertex_shader, const Shader& fragment_shader) {
	load(vertex_shader, fragment_shader);	
}

ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept {
	swap(other);
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) noexcept {
	if (this != &other) {
		release();
		swap(other);
	}

	return *this;
}

ShaderProgram::~ShaderProgram() {
	release();
}

void ShaderProgram::use() const {
	if (shader_program_ptr == 0) {
		throw std::runtime_error("Shader Program not ready\n");
	}

	glUseProgram(shader_program_ptr);
}

void ShaderProgram::set_uniform(const std::string& uniform_name, const glm::mat4& value) {
	glUniformMatrix4fv(get_uniform_location(uniform_name), 1, GL_FALSE, glm::value_ptr(value));
}

void ShaderProgram::set_uniform(const std::string& uniform_name, const glm::vec3& value) {
	glUniform3fv(get_uniform_location(uniform_name), 1, glm::value_ptr(value));
}

void ShaderProgram::set_uniform(const std::string& uniform_name, GLfloat value) {
	glUniform1f(get_uniform_location(uniform_name), value);
}

GLuint ShaderProgram::get_uniform_location(const std::string& uniform_name) {
	GLuint location;
	if (uniform_cache.count(uniform_name) == 0) {
		location = glGetUniformLocation(shader_program_ptr, uniform_name.c_str());
		uniform_cache[uniform_name] = location;
	}
	else 
		location = uniform_cache.at(uniform_name);
	return location;
}

void ShaderProgram::load(const Shader& vertex_shader, const Shader& fragment_shader) {
	shader_program_ptr = glCreateProgram();
	glAttachShader(shader_program_ptr, vertex_shader.get_shader_ptr());
	glAttachShader(shader_program_ptr, fragment_shader.get_shader_ptr());
	glLinkProgram(shader_program_ptr);

	GLint success;
	GLchar info_log[512];
	glGetProgramiv(shader_program_ptr, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(shader_program_ptr, 512, NULL, info_log);
		throw std::runtime_error("Failed to link shaders\n" + std::string(info_log));
	}
}

void ShaderProgram::release() {
	if (shader_program_ptr == 0)
		return;

	glDeleteProgram(shader_program_ptr);
}

void ShaderProgram::swap(ShaderProgram& other) {
	uniform_cache.swap(other.uniform_cache);
	std::swap(shader_program_ptr, other.shader_program_ptr);
}
