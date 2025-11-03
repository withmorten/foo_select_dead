#include "foo_select_dead.h"

#include <helpers/foobar2000+atl.h>

#include <MemoryMgr.h>
#include <Trampoline.h>
#include <Patterns.h>

using namespace hook;
using namespace Memory::VP;
using namespace pfc;

class NOVTABLE threaded_process_callback_mark_dead : public threaded_process_callback
{
public:
	const service_ptr_t<ui_edit_context> m_api;
	metadb_handle_list_t<alloc_fast> m_data;
	bit_array_bittable m_mask;
};

class NOVTABLE hook_ui_edit_context : public ui_edit_context
{
public:
	void hook_remove_items(const bit_array &mask)
	{
		update_selection(bit_array_true(), mask);
	}
};

void init_foo_select_dead()
{
	auto remove_dead_items_pattern = pattern("48 8B 4F 08 48 8B 01 FF 90 C0 00 00 00 48 8B 4F 08 48 8B 01 48 8D 55 E0 FF 90 A0 00 00 00");

	if (remove_dead_items_pattern.count(1).size() == 1)
	{
		uintptr_t undo_backup_address = (uintptr_t)remove_dead_items_pattern.get_first(0);

		Nop(undo_backup_address, 4 + 3 + 6); // undo_backup

		// Nop(undo_backup_address + 4 + 3 + 6, 4 + 3 + 4 + 6); // remove_items

		uintptr_t remove_items_address = undo_backup_address + 4 + 3 + 6 + 4 + 3 + 4;

		auto trampoline = Trampoline::MakeTrampoline(remove_items_address);

		InjectHook(remove_items_address, trampoline->Jump(&hook_ui_edit_context::hook_remove_items));

		Patch(remove_items_address, (BYTE)0xE8);
		Nop(remove_items_address + 5, 1);
	}

	auto remove_dupe_items_pattern = pattern("48 8B 4D 20 48 8B 01 FF 90 C0 00 00 00 48 8B 4D 20 48 8B 01 48 8D 55 E0 FF 90 A0 00 00 00");

	if (remove_dupe_items_pattern.count(1).size() == 1)
	{
		uintptr_t undo_backup_address = (uintptr_t)remove_dupe_items_pattern.get_first(0);

		Nop(undo_backup_address, 4 + 3 + 6); // undo_backup

		// Nop(undo_backup_address + 4 + 3 + 6, 4 + 3 + 4 + 6); // remove_items

		uintptr_t remove_items_address = undo_backup_address + 4 + 3 + 6 + 4 + 3 + 4;

		auto trampoline = Trampoline::MakeTrampoline(remove_items_address);

		InjectHook(remove_items_address, trampoline->Jump(&hook_ui_edit_context::hook_remove_items));

		Patch(remove_items_address, (BYTE)0xE8);
		Nop(remove_items_address + 5, 1);
	}

#if 0
	auto remove_dead_items_str_pattern = pattern("52 65 6D 6F 76 65 20 64 65 61 64 20 69 74 65 6D 73 00");

	if (remove_dead_items_str_pattern.count(1).size() == 1)
	{
		uintptr_t address = (uintptr_t)remove_dead_items_str_pattern.get_first(0);

		char str[] = "Select dead items";
		WriteValue(address, str);
	}

	auto remove_dupe_items_str_pattern = pattern("52 65 6D 6F 76 65 20 64 75 70 6C 69 63 61 74 65 73 00");

	if (remove_dupe_items_str_pattern.count(1).size() == 1)
	{
		uintptr_t address = (uintptr_t)remove_dupe_items_str_pattern.get_first(0);

		char str[] = "Select duplicates";
		WriteValue(address, str);
	}
#endif
}
