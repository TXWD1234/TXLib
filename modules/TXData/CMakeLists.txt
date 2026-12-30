# Copyright (c) 2025 TXLib. Licensed under the MIT License.
# Module: TXData

tx_txlib_module(
	LIB_TYPE STATIC
	PUBLIC_HEADERS
		"data.h"
	IMPL_HEADERS
		"circular_array.hpp"
		"parted_array.hpp"
		"sorted_array.hpp"
		"data_utils.hpp"
		"value_group.hpp"
		"circular_queue.hpp"
		"binary_set_view.hpp"
		"avl_tree.hpp"
		"grow_array.hpp"
		"basic_storage.hpp"
		"ring_buffer.hpp"
		"hash_set.hpp"
		"freelist.hpp"
		"data_foundation.hpp"
		"allocator.hpp"
		"overlay.hpp"
		"parted_view.hpp"
		"container_viewing_interface.hpp"
		"alternating_buffer.hpp"
		"consume_array.hpp"
	SOURCES
		"parted_arr.cpp"
)