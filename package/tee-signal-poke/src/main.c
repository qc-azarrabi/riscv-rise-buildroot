// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (C) 2026
 *
 * tee-signal-poke - fire the OP-TEE -> REE async-notification doorbell on
 * demand. Opens a session to the tee_signal_poke pseudo TA and invokes its
 * RAISE command, which calls notif_send_async() in OP-TEE. That raises the
 * RPMI TEE SIGNAL_RAISE(target=REE) which OpenSBI turns into a System MSI to
 * Linux, exercising the live doorbell path end to end.
 *
 * Usage: tee-signal-poke [value] [count]
 *   value  async value to signal (default 0 = do-bottom-half)
 *   count  number of times to raise (default 1)
 */

#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <tee_client_api.h>

#define PTA_TEE_SIGNAL_POKE_UUID \
	{ 0xf0e5a9b1, 0x3c7d, 0x4e2a, \
	  { 0x9b, 0x6f, 0x1a, 0x2b, 0x3c, 0x4d, 0x5e, 0x6f } }

#define PTA_TEE_SIGNAL_POKE_CMD_RAISE 0

int main(int argc, char *argv[])
{
	TEEC_Context ctx;
	TEEC_Session sess;
	TEEC_Operation op;
	TEEC_UUID uuid = PTA_TEE_SIGNAL_POKE_UUID;
	TEEC_Result res;
	uint32_t eo = 0;
	uint32_t value = 0;
	int count = 1;
	int i;

	if (argc > 1)
		value = (uint32_t)strtoul(argv[1], NULL, 0);
	if (argc > 2)
		count = atoi(argv[2]);

	res = TEEC_InitializeContext(NULL, &ctx);
	if (res != TEEC_SUCCESS)
		errx(1, "TEEC_InitializeContext failed: 0x%x", res);

	res = TEEC_OpenSession(&ctx, &sess, &uuid, TEEC_LOGIN_PUBLIC,
			       NULL, NULL, &eo);
	if (res != TEEC_SUCCESS)
		errx(1, "TEEC_OpenSession failed: 0x%x origin 0x%x", res, eo);

	for (i = 0; i < count; i++) {
		memset(&op, 0, sizeof(op));
		op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_NONE,
						 TEEC_NONE, TEEC_NONE);
		op.params[0].value.a = value;

		res = TEEC_InvokeCommand(&sess, PTA_TEE_SIGNAL_POKE_CMD_RAISE,
					 &op, &eo);
		if (res != TEEC_SUCCESS)
			errx(1, "TEEC_InvokeCommand failed: 0x%x origin 0x%x",
			     res, eo);

		printf("tee-signal-poke: raised async value %u (%d/%d)\n",
		       value, i + 1, count);
	}

	TEEC_CloseSession(&sess);
	TEEC_FinalizeContext(&ctx);

	return 0;
}
