#ifndef CHENC_VDISK_VDISK_HPP
#define CHENC_VDISK_VDISK_HPP

#include <cstdint>
#include <filesystem>
#include <limits>
#include <span>
#include <vector>

#include "error.hpp"
#include "vinfo.hpp"
#include "vpath.hpp"

namespace chenc::vdisk_ {
	/**
	 * @brief 虚拟磁盘。
	 * @note vpath 会自动进行链接跳转，故没有独立接口。
	 * @note 虚拟文件系统带有 块压缩 块偏移引用 共用重复块 写时拷贝等特性，力求最小化磁盘空间占用。
	 */
	class vdisk {
	public:
		using bytes = std::span<uint8_t>;
		using bytesc = std::span<const uint8_t>;
		using bytesv = std::vector<uint8_t>;
		using type_t = vtype;

		/**
		 * @brief 表示读取到文件末尾。
		 */
		static constexpr uint64_t npos = std::numeric_limits<uint64_t>::max();

		/**
		 * @brief 表示虚拟磁盘创建配置。
		 */
		struct config_t {
			/**
			 * @brief 表示虚拟磁盘数据压缩方式。
			 */
			enum class compress {
				none,	// 不压缩。
				ZSTDL,	// ZSTD 低压缩。
				ZSTDM,	// ZSTD 中压缩。
				ZSTDH,	// ZSTD 高压缩。
				LZ4L,	// LZ4 低压缩。
				LZ4M,	// LZ4 中压缩。
				LZ4H,	// LZ4 高压缩。
				LZMA2L, // LZMA2 低压缩。
				LZMA2M, // LZMA2 中压缩。
				LZMA2H, // LZMA2 高压缩。
			};

			compress compress_ = compress::ZSTDL;		// 默认压缩方式。
			uint64_t max_size_ = npos;					// 虚拟磁盘最大容量。
			uint64_t max_node_ = npos;					// 虚拟磁盘最大对象数量。
			uint64_t max_use_size_ = npos;				// 虚拟磁盘最大实际占用空间。
			uint64_t block_byte_ = 64ull * 1024;		// 数据块大小。
			uint64_t cache_byte_ = 64ull * 1024 * 1024; // 缓存大小。
			uint64_t dir_max_node_ = npos;				// 目录内最大对象数量。
			uint64_t vpath_max_level_ = npos;			// vpath最大层级数。
			uint64_t vpath_max_len_ = npos;				// vpath最大名称长度。
		};

		/**
		 * @brief 表示虚拟磁盘整体状态。
		 */
		struct status_t {
			uint64_t physical_size_ = 0;	   // 宿主磁盘实际占用空间。
			uint64_t virtual_size_ = 0;		   // 虚拟磁盘逻辑占用空间。
			uint64_t total_block_count_ = 0;   // 当前物理数据块总数。
			uint64_t used_block_count_ = 0;	   // 当前已使用数据块总数。
			uint64_t file_count_ = 0;		   // 文件总数。
			uint64_t dir_count_ = 0;		   // 目录总数。
			uint64_t symbolic_link_count_ = 0; // 软链接总数。
			uint64_t hard_link_count_ = 0;	   // 硬链接总数。
		};

		/**
		 * @brief 创建虚拟磁盘。
		 * @param path 保存路径。
		 * @param conf 创建配置。
		 * @return 创建成功时返回 true。
		 */
		error_t create(std::filesystem::path path, config_t conf = {});

		/**
		 * @brief 连接已有虚拟磁盘。
		 * @param path 虚拟磁盘文件路径。
		 * @return 连接成功时返回 true。
		 */
		error_t open(std::filesystem::path path);

		/**
		 * @brief 断开当前虚拟磁盘。
		 * @return 断开成功时返回 true。
		 */
		error_t close();

		/**
		 * @brief 当前是否加载了虚拟磁盘。
		 * @return 当前是否加载了虚拟磁盘。
		 */
		error_t is_open() const;

		/**
		 * @brief 清空虚拟磁盘内容。
		 * @return 清空成功时返回 true。
		 */
		error_t clear();

		/**
		 * @brief 压缩虚拟磁盘。
		 * @note 会压缩节点布局，分析存储模式，优化物理文件占用。
		 * @return 压缩成功时返回 true。
		 */
		error_t compact();

		/**
		 * @brief 获取虚拟磁盘状态。
		 * @return 虚拟磁盘状态。
		 */
		status_t status() const;

		/**
		 * @brief 读取文件。
		 * @param path 文件路径。
		 * @param pos 读取位置。
		 * @param len 读取长度，传入 npos 表示读取到文件末尾。
		 * @param data 输出缓冲区-如果空间不足，会扩容。
		 * @return 文件数据。
		 */
		bytesv read(vpath path, uint64_t pos = 0, uint64_t len = npos, bytesv&& data = {}) const;

		/**
		 * @brief 读取文件。
		 * @param path 文件路径。
		 * @param pos 读取位置。
		 * @param len 读取长度，传入 npos 表示读取到文件末尾。
		 * @param data 输出缓冲区-如果空间不足，会抛异常。
		 * @return 文件数据。
		 */
		bytes read(vpath path, uint64_t pos = 0, uint64_t len = npos, bytes data) const;

		/**
		 * @brief 写入文件。
		 * @param path 文件路径。
		 * @param data 写入数据。
		 * @param pos 写入位置。
		 * @return 写入成功时返回 true。
		 */
		error_t write(vpath path, const bytesc data, uint64_t pos = 0);

		/**
		 * @brief 获取对象类型。
		 * @param path 对象路径。
		 * @return 对象类型。
		 */
		type_t type(vpath path) const;

		/**
		 * @brief 获取对象状态。
		 * @param path 对象路径。
		 * @return 对象状态。
		 */
		vinfo node_status(vpath path) const;

		/**
		 * @brief 枚举目录内容。
		 * @param path 目录路径。
		 * @return 目录内对象状态列表。
		 */
		std::vector<vinfo> list(vpath path) const;

		/**
		 * @brief 删除对象。
		 * @param path 对象路径。
		 * @return 删除成功时返回 true。
		 */
		error_t remove(vpath path);

		/**
		 * @brief 修改文件大小。
		 * @param path 文件路径。
		 * @param size 文件大小。
		 * @return 修改成功时返回 true。
		 */
		error_t resize(vpath path, uint64_t size);

		/**
		 * @brief 创建目录。
		 * @param path 目录路径。
		 * @return 创建成功时返回 true。
		 */
		error_t create_dir(vpath path);

		/**
		 * @brief 创建软链接。
		 * @param path 被链接的目标路径。
		 * @param link_path 新建软链接路径。
		 * @return 创建成功时返回 true。
		 */
		error_t create_link(vpath path, vpath link_path);

		/**
		 * @brief 创建硬链接。
		 * @param path 被链接的目标路径。
		 * @param link_path 新建硬链接路径。
		 * @return 创建成功时返回 true。
		 */
		error_t create_hard_link(vpath path, vpath link_path);

		/**
		 * @brief 复制对象。
		 * @param path 原路径。
		 * @param copy_path 复制路径。
		 * @return 复制成功时返回 true。
		 */
		error_t copy(vpath path, vpath copy_path);

		/**
		 * @brief 重命名对象。
		 * @param path 原路径。
		 * @param new_path 新路径。
		 * @return 重命名成功时返回 true。
		 */
		error_t rename(vpath path, vpath new_path);

		/**
		 * @brief 从物理文件系统迁移对象到虚拟文件系统。
		 * @param path 源路径。
		 * @param vpath 目标路径。
		 * @return 迁移成功时返回 true。
		 */
		error_t migrate(std::filesystem::path path, vpath vpath);

		/**
		 * @brief 从虚拟文件系统迁移对象到物理文件系统。
		 * @param vpath 源路径。
		 * @param path 目标路径。
		 * @return 迁移成功时返回 true。
		 */
		error_t migrate(vpath vpath, std::filesystem::path path) const;
	};

} // namespace chenc::vdisk_

#endif
