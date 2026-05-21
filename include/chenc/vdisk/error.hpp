#ifndef CHENC_VDISK_ERROR_HPP
#define CHENC_VDISK_ERROR_HPP

#include <cstdint>

#include "vpath.hpp"

namespace chenc::vdisk_ {
	enum class error_t : uint16_t {
		none = 0, // 正常
	};
} // namespace chenc::vdisk_

#endif
