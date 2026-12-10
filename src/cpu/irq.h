#pragma once

#include <stdint.h>

// Primitive locking mechaism to stop interupts, until a scheduler is done
uint64_t _irq_save();
void _irq_restore(uint64_t flags);