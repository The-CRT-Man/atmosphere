#pragma once

#include <string_view>
#include <string>
#include <unordered_map>

#include <GL/glew.h>
#include <GL/gl.h>

#include <glm/glm.hpp>

enum class ShaderType : GLenum {
	Vertex = GL_VERTEX_SHADER,
	Fragment = GL_FRAGMENT_SHADER
};

class Shader {
public:
	Shader() = default;
	virtual ~Shader();

	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;

	Shader(Shader&& other) noexcept = delete;
	Shader& operator=(Shader&& other) noexcept = delete;

	void load_from_source(const std::string& identifier, const std::string& source, ShaderType shader_type);
	void load_from_file(std::string_view path, ShaderType shader_type);

	GLuint get_shader_ptr() const;

private:
	static std::string parse_includes(std::string_view source);
	static std::string load_source_from_file(std::string_view path);

	GLuint shader_ptr = 0;
};

class ShaderProgram {
public:
	ShaderProgram(std::string_view vertex_shader_path, std::string_view fragment_shader_path);
	ShaderProgram(const Shader& vertex_shader, const Shader& fragment_shader);


	ShaderProgram(const ShaderProgram&) = delete;
	ShaderProgram& operator=(const ShaderProgram&) = delete;

	ShaderProgram(ShaderProgram&& other) noexcept;
	ShaderProgram& operator=(ShaderProgram&& other) noexcept;

	virtual ~ShaderProgram();
	void use() const;

	void set_uniform(const std::string& uniform_name, const glm::mat4& value);
	void set_uniform(const std::string& uniform_name, const glm::vec3& value);
	void set_uniform(const std::string& uniform_name, GLfloat value);

	void swap(ShaderProgram& other);

private:
	void load(const Shader& vertex_shader, const Shader& fragment_shader);

	GLuint get_uniform_location(const std::string& uniform_name);

	void release();

	GLuint shader_program_ptr = 0;

	std::unordered_map<std::string, GLuint> uniform_cache;
};
