#ifndef CHENC_VDISK_VINFO_HPP
#define CHENC_VDISK_VINFO_HPP

#include <cstddef>
#include <cstdint>
#include <variant>

#include "vpath.hpp"

namespace chenc::vdisk_ {
	/**
	 * @brief 表示虚拟磁盘内部对象类型。
	 */
	enum class vtype {
		none, // 路径不存在。
		file, // 文件。
		dir,  // 目录。
		link, // 符号链接。
	};

	/**
	 * @brief 表示虚拟磁盘内部对象信息。
	 */
	struct vinfo {
		bool exists_ = false;	   // 对象是否存在。
		vtype type_ = vtype::none; // 对象类型。
		int64_t create_time_ = 0;  // 创建时间。 1970年1月1日00:00:00 ± ns
		int64_t modify_time_ = 0;  // 修改时间。 1970年1月1日00:00:00 ± ns
		vpath path_;			   // 路径。
		struct file {
			uint64_t size_ = 0; // 文件大小。
		};
		struct dir {
			uint64_t count_ = 0; // 目录下对象数量。
		};
		struct link {
			vpath link_path_; // 软链接的目标路径。
		};
		std::variant<std::nullptr_t, file, dir, link> type_;
	};
} // namespace chenc::vdisk_

#endif
