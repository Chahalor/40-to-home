#!/usr/bin/env python3

import argparse
import sys, os
import string
from cryptography.fernet import Fernet, InvalidToken
import hmac, hashlib, struct, time

MIN_KEY_LEN		= 64
# generate with: python3 -c "from cryptography.fernet import Fernet; print(Fernet.generate_key())"
MASTER_KEY		= b'KyaifavHXFTEFhp8n2zAwaiSqgYSCGmWt8sllXpZpp8='
OTP_KEY_FILE	= 'ft_otp.key'

def hotp(
	secret,
	counter
) -> str:
	msg = struct.pack(">Q", counter)	# '>' -> big edian | Q -> integer

	h = hmac.new(secret, msg, hashlib.sha1).digest()

	offset = h[-1] & 0x0f
	code = int.from_bytes(h[offset:offset + 4], "big") & 0x7fffffff

	return (f"{code % 1_000_000:06d}")

# write the ft_otp.key file (-g)
def store(
	filename: str,
	outfile: str
) -> int:
	key = None
	with open(filename) as f:
		raw = f.read().strip()

		if len(raw) < MIN_KEY_LEN:
			raise ValueError(f"the len of the key in {filename} must do at least {MIN_KEY_LEN} char")
		elif len(raw) % 2 != 0:
			raise ValueError(f"The len of the hexa key in {filename} must be a even number")
		elif not all(c in string.hexdigits for c in raw):
			raise ValueError(f"The key in {filename} must only be composed of hexadecimal")

		key = bytes.fromhex(raw)

	token = Fernet(MASTER_KEY).encrypt(key)
	with open(outfile, "wb") as f:
		f.write(token)
	os.chmod(outfile, 0o600)

	print(f"key successfully stored in {outfile}")

	return 0

# generate the one time code (-k)
def generate(
	filename: str,
	outfile: str
) -> int:
	secret = None

	with open(filename, "rb") as f:
		token = f.read().strip()

		try:
			secret = Fernet(MASTER_KEY).decrypt(token)
		except InvalidToken:
			raise ValueError("invalid or corrupted key file")

	counter = int(time.time()) // 30

	if outfile:
		with open(outfile, "w") as f:
			print(hotp(secret, counter), file=f)
	else:
		print(hotp(secret, counter))

	return 0


def main() -> int:
	parser = argparse.ArgumentParser(prog="ft_otp", description="TOTP generator")

	group = parser.add_mutually_exclusive_group(required=True)

	group.add_argument("-g",	metavar="HEXFILE", help="Store the hex encrypted key in the ft_otp.key")
	group.add_argument("-k",	metavar="KEYFILE", help="generate a one time use password")
	parser.add_argument("-o",	metavar="OUTFILE", help="the output file", required=False)

	args = parser.parse_args()

	if args.g:
		out = OTP_KEY_FILE;

		if args.o:
			out = args.o

		return store(args.g, out)
	elif args.k:
		return generate(args.k, args.o or None)

	return (1)

if __name__ == "__main__":
	try:
		sys.exit(main())
	except Exception as e:
		print(f"ft_otp: error: {e}", file=sys.stderr)
		sys.exit(1)
