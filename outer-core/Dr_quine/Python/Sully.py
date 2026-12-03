from os import system
from sys import executable

def name(i):
	return f"Sully_{i - 1}.py"

def f():
	return 'from os import system\nfrom sys import executable\n\ndef name(i):\n\treturn f"Sully_{i - 1}.py"\n\ndef f():\n\treturn %r\n\ni = %d\nif i > 0:\n\ttry:\n\t\twith open(name(i), "w") as fd:\n\t\t\tfd.write(f() %% (f(), i - 1))\n\texcept OSError:\n\t\texit(1)\n\n\tsystem(f"{executable} -O {name(i)}")\n'

i = 5
if i > 0:
	try:
		with open(name(i), "w") as fd:
			fd.write(f() % (f(), i - 1))
	except OSError:
		exit(1)

	system(f"{executable} -O {name(i)}")
