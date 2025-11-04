#include <linux/module.h>
#define INCLUDE_VERMAGIC
#include <linux/build-salt.h>
#include <linux/elfnote-lto.h>
#include <linux/export-internal.h>
#include <linux/vermagic.h>
#include <linux/compiler.h>

BUILD_SALT;
BUILD_LTO_INFO;

MODULE_INFO(vermagic, VERMAGIC_STRING);
MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};

#ifdef CONFIG_MITIGATION_RETPOLINE
MODULE_INFO(retpoline, "Y");
#endif



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x88db9f48, "__check_object_size" },
	{ 0x13c49cc2, "_copy_from_user" },
	{ 0xed42a2a8, "pcpu_hot" },
	{ 0x66cca4f9, "__x86_indirect_thunk_rcx" },
	{ 0x3c3fce39, "__local_bh_enable_ip" },
	{ 0xba8fbd64, "_raw_spin_lock" },
	{ 0xb5b54b34, "_raw_spin_unlock" },
	{ 0x437e75e8, "skb_push" },
	{ 0xb0e602eb, "memmove" },
	{ 0xe24df9f9, "pskb_expand_head" },
	{ 0xec2fdc97, "kmalloc_caches" },
	{ 0x96af0f28, "kmalloc_trace" },
	{ 0xb93bb43f, "misc_register" },
	{ 0x37a0cba, "kfree" },
	{ 0x8be71edf, "init_net" },
	{ 0x1112f9a8, "inet_get_local_port_range" },
	{ 0xf0fdf6cb, "__stack_chk_fail" },
	{ 0x9c56ab6e, "dev_get_by_name" },
	{ 0xc7a4fbed, "rtnl_lock" },
	{ 0x794e1ee7, "dev_set_promiscuity" },
	{ 0x569b64e6, "netdev_rx_handler_unregister" },
	{ 0x316c40ca, "netdev_rx_handler_register" },
	{ 0xed4cd055, "netdev_update_features" },
	{ 0x6e720ff2, "rtnl_unlock" },
	{ 0xc3690fc, "_raw_spin_lock_bh" },
	{ 0xe46021ca, "_raw_spin_unlock_bh" },
	{ 0xece77532, "misc_deregister" },
	{ 0xa916b694, "strnlen" },
	{ 0xcbd4898c, "fortify_panic" },
	{ 0x6b10bee1, "_copy_to_user" },
	{ 0x48d88a2c, "__SCT__preempt_schedule" },
	{ 0x97651e6c, "vmemmap_base" },
	{ 0xfb4a548, "__skb_gso_segment" },
	{ 0x94968579, "skb_copy" },
	{ 0x7a021822, "skb_clone" },
	{ 0xec844ca4, "dev_kfree_skb_any_reason" },
	{ 0x878947d7, "sk_skb_reason_drop" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0x7cd8d75e, "page_offset_base" },
	{ 0x57bc19d2, "down_write" },
	{ 0xce807a25, "up_write" },
	{ 0x3233c9ec, "remap_pfn_range" },
	{ 0x4c9d28b0, "phys_base" },
	{ 0x92997ed8, "_printk" },
	{ 0xc21e586c, "consume_skb" },
	{ 0x65487097, "__x86_indirect_thunk_rax" },
	{ 0x10e74b37, "__netdev_alloc_skb" },
	{ 0xb1d6f3f2, "module_layout" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "5EC0D1C7174B3D9F801DBF8");
MODULE_INFO(rhelversion, "9.7");
