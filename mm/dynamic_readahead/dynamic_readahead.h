/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2021 Oplus. All rights reserved.
 */

#ifndef _DYNAMIC_READAHEAD_H
#define _DYNAMIC_READAHEAD_H

#include <linux/healthinfo/fg.h>
#include <linux/sched/rt.h>
#include <linux/fs.h>

#ifdef CONFIG_OPLUS_FEATURE_SCHED_ASSIST
extern bool test_task_ux(struct task_struct *task);
#endif

extern int dynamic_readahead_enable;

void adjust_readaround(struct file_ra_state *ra, pgoff_t offset);
unsigned long adjust_readahead(struct file_ra_state *ra, unsigned long max_pages);

#endif /* _DYNAMIC_READAHEAD_H */
