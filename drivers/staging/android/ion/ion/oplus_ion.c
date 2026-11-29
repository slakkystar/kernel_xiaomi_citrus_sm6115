// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2018-2021 Oplus. All rights reserved.
 */

#include <linux/atomic.h>
#include <linux/types.h>
#include <linux/version.h>

#include "../ion.h"

atomic_long_t ion_total_size;
#ifdef CONFIG_OPLUS_ION_BOOSTPOOL
atomic_long_t boost_pool_pages = ATOMIC64_INIT(0);
#endif
bool ion_cnt_enable = true;

unsigned long ion_total(void)
{
	if (!ion_cnt_enable)
		return 0;
	return (unsigned long)atomic_long_read(&ion_total_size);
}
