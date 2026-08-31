################################################################################
#
# tee-signal-poke
#
################################################################################

TEE_SIGNAL_POKE_VERSION = 1.0
TEE_SIGNAL_POKE_SITE = $(TEE_SIGNAL_POKE_PKGDIR)/src
TEE_SIGNAL_POKE_SITE_METHOD = local
TEE_SIGNAL_POKE_LICENSE = BSD-2-Clause
TEE_SIGNAL_POKE_DEPENDENCIES = optee-client

define TEE_SIGNAL_POKE_BUILD_CMDS
	$(TARGET_CC) $(TARGET_CFLAGS) $(TARGET_LDFLAGS) \
		-o $(@D)/tee-signal-poke $(@D)/main.c -lteec
endef

define TEE_SIGNAL_POKE_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/tee-signal-poke \
		$(TARGET_DIR)/usr/bin/tee-signal-poke
endef

$(eval $(generic-package))
