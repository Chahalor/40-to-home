# super comment of death
CODE = '# super comment of death\nCODE = %r\nRUN = %r\nf = lambda: CODE\n\nexec(RUN %% (f() %% (CODE, RUN)))\n'
RUN = "open('Grace_kid.py', 'w').write(%r)"
f = lambda: CODE

exec(RUN % (f() % (CODE, RUN)))
