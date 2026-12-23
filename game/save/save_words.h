#pragma once

class Core;

namespace crashbash::save {

// The words of the save, load and unlock screens, about saved games instead of a memory card. Each call follows the
// authenticated read of the module that holds them.
void rewordBoot(Core &core);
void rewordMenu(Core &core);

} // namespace crashbash::save
