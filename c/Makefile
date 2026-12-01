compileapp:
	@gcc app.c -o app $(shell pkg-config --cflags --libs libcurl libxml-2.0)

clean:
	@rm -f app

.PHONY: clean compileapp