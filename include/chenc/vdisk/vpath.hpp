#ifndef CHENC_VDISK_VPATH_HPP
#define CHENC_VDISK_VPATH_HPP

#include <string>
#include <string_view>

namespace chenc::vdisk_ {
	/**
	 * @brief 表示虚拟磁盘内部路径。
	 */
	class vpath {
	public:
		/**
		 * @brief 创建空虚拟路径。
		 */
		vpath();

		/**
		 * @brief 从字符串创建虚拟路径。
		 * @param path 虚拟路径文本。
		 */
		vpath(std::string path);

		/**
		 * @brief 从字符串视图创建虚拟路径。
		 * @param path 虚拟路径文本。
		 */
		vpath(std::string_view path);

		/**
		 * @brief 从 C 字符串创建虚拟路径。
		 * @param path 虚拟路径文本。
		 */
		vpath(const char *path);

		/**
		 * @brief 获取路径文本。
		 * @return 路径文本。
		 */
		const std::string &string() const noexcept;

		/**
		 * @brief 判断路径是否为空。
		 * @return 路径为空时返回 true。
		 */
		bool empty() const noexcept;

		/**
		 * @brief 比较两个虚拟路径是否相等。
		 * @param left 左侧虚拟路径。
		 * @param right 右侧虚拟路径。
		 * @return 两个路径相等时返回 true。
		 */
		friend bool operator==(const vpath &left, const vpath &right) noexcept;

	private:
		std::string path_;
	};

} // namespace chenc::vdisk_

#endif
