#!/usr/bin/env python3

import argparse
import sys

import hmac, hashlib
digest = hmac.new(secret_bytes, counter_bytes, hashlib.sha1).digest()  # 20 octets

import struct, time
counter_bytes = struct.pack(">Q", int(time.time()) // 30)

from cryptography.fernet import Fernet, InvalidToken

master = Fernet.generate_key()          # 32 octets base64, à garder quelque part
f = Fernet(master)
token = f.encrypt(secret_bytes)         # à écrire dans ft_otp.key
secret_bytes = f.decrypt(token)         # lève InvalidToken si le fichier a été modifié

MIN_KEY_LEN = 64
MASTER_KEY = b"master key trust me"

def encrypt(
	key
) -> None:
	master = Fernet.generate_key()
	f = Fernet(master)

	with open("opt.key", "wb") as out:
		out.write(f.encrypt(MASTER_KEY))


def generate(
	filename: str
) -> int:
	try:
		key = None
		with open(filename) as f:
			raw = f.read().strip()

			if len(raw) < MIN_KEY_LEN:
				raise ValueError(f"key must be {MIN_KEY_LEN} hexadecimal characters")
			key = raw.fromhex(raw)

	except Exception as e:
		print(f"ft_otp: error: {e}", file=sys.stderr)
		sys.exit(1)

	return 0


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

	if args.g:
		return generate()
	elif args.k:
		return store()
	else:
		print("unsupported or missing option", where=stderr)
		parser.print_help()

	return (1)

if __name__ == "__main__":
	exit(main())
