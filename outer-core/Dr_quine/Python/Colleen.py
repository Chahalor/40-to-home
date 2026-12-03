#a
def f():return'#a\ndef f():return%r\ndef main():print(f()%%f())#b\nmain()'
def main():print(f()%f())#b
main()
