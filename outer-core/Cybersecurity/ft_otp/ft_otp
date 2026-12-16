#!/usr/bin/env python3

import argparse
import sys
import os
import string
from cryptography.fernet import Fernet, InvalidToken

MIN_KEY_LEN = 64
# generate with: python3 -c "from cryptography.fernet import Fernet; print(Fernet.generate_key())"
MASTER_KEY = b'KyaifavHXFTEFhp8n2zAwaiSqgYSCGmWt8sllXpZpp8='
OTP_KEY_FILE = 'ft_otp.key'

# generate the one time code (-k)
def generate(
	filename: str
) -> int:
	key = None
	with open(filename) as f:
		raw = f.read().strip()

		if len(raw) < MIN_KEY_LEN:
			raise ValueError(f"the len of the key in {filename} must do at least {MIN_KEY_LEN} char")
		elif not all(c in string.hexdigits for c in raw):
			raise ValueError(f"The key in {filename} must only be composed of hexadecimal")

		key = bytes.fromhex(raw)

	token = Fernet(MASTER_KEY).encrypt(key)
	with open(OTP_KEY_FILE, "wb") as f:
		f.write(token)
	os.chmod(OTP_KEY_FILE, 0o600)

	print(f"key successfully stored in {OTP_KEY_FILE}")

	return 0

# write the otp.key file (-g)
def store(
	filename: str
) -> int:
	return 0


def main() -> int:
	parser = argparse.ArgumentParser(prog="ft_otp", description="TOTP generator")

	group = parser.add_mutually_exclusive_group(required=True)

	group.add_argument("-g", metavar="HEXFILE", help="Store the hex encrypted key in the ft_otp.key")
	group.add_argument("-k", metavar="KEYFILE", help="generate a one time use password")
	args = parser.parse_args()

	if args.k:
		return generate(args.k)
	elif args.g:
		return store(args.g)

	return (1)

if __name__ == "__main__":
	# try:
		exit(main())
	# except Exception as e:
	# 	print(f"ft_otp: error: {e}", file=sys.stderr)
