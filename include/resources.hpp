#pragma once 

#include <string>

namespace res {
	inline constexpr unsigned char earth_texture[] = {
		#embed "../res/earth.png"
	};

	inline constexpr std::size_t earth_texture_size = sizeof(earth_texture);
};
