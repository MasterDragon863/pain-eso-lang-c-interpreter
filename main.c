#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define false 0;
#define true 1;
typedef unsigned char u8;
typedef unsigned char bool;

#define INST_SIZE 5
#define HEX_SIZE ((INST_SIZE - 1) / 2)
#define MEM_SIZE 0x100

struct inst {
	char   op;
	u8     src, dest;
	size_t id;
};

char *read_file(const char *path);
void  parse_inst(struct inst inst);
u8    parse_hex(char c[HEX_SIZE]);

size_t cur	     = 0;
char   mem[MEM_SIZE] = {0};

int main(int argc, char **argv)
{
	char	   *f	   = NULL;
	char	    str[6] = {0};
	struct inst inst   = {0, 0, 0, 0};

	if (argc != 2) {
		fprintf(stderr,
			"FATAL:	Invalid Number of arguments passed, expected "
			"1, "
			"recieved: %d\n",
			argc - 1);
		exit(EXIT_FAILURE);
	}

	f = read_file(argv[1]);
	for (;;) {
		memmove(str, (f + cur * INST_SIZE), INST_SIZE);
		str[5] = '\0';
		if (strlen(str) == 0) break;
		if (strlen(str) < 5) {
			fprintf(stderr,
				"FATAL:	Instruction size too small. Failed at "
				"inst: %lu \n",
				cur + 1);
			exit(EXIT_FAILURE);
		}
		inst.op	  = str[0];
		inst.src  = parse_hex(&str[1]);
		inst.dest = parse_hex(&str[3]);
		inst.id	  = cur;
		parse_inst(inst);
		cur++;
	}
	return EXIT_SUCCESS;
}

bool is_valid_c(char c)
{
	if (c >= '0' && c <= '9') return true;
	if (c >= 'A' && c <= 'F') return true;
	switch (c) {
	case '*':
	case '|':
	case '\\':
	case '/':
	case '+':
	case '-':
	case '[':
	case ']':
	case '=':
	case '<':
	case '>':
		return true;
		break;
	}
	return false;
}

char *read_file(const char *path)
{
	FILE  *f   = NULL;
	size_t sz  = 0;
	char  *buf = NULL;
	char   c   = 0;
	size_t off = 0;

	f = fopen(path, "rb");
	if (f == NULL) {
		fprintf(stderr, "FATAL:	Failed to read file: %s\n", path);
		exit(EXIT_FAILURE);
	}

	fseek(f, 0L, SEEK_END);
	sz = ftell(f);
	fseek(f, 0L, SEEK_SET);

	buf = malloc(sz + 1);
	if (buf == NULL) {
		fprintf(stderr,
			"FATAL:	Failed to allocate contents for file: %s\n",
			path);
		exit(EXIT_FAILURE);
	};

	for (;;) {
		c = fgetc(f);
		if (c == EOF) break;
		if (!is_valid_c(c)) continue;
		buf[off++] = c;
	}
	buf[off++] = '\0';
	buf	   = realloc(buf, off);
	fclose(f);

	return buf;
}

void parse_inst(struct inst inst)
{
	char c;
	switch (inst.op) {
	case '*':
		mem[inst.dest] = inst.src;
		break;
	case '|':
		mem[inst.dest] = mem[inst.src];
		break;
	case '\\':
		mem[(int)mem[inst.dest]] = mem[inst.src];
		break;
	case '/':
		mem[inst.dest] = mem[(int)mem[inst.src]];
		break;
	case '+':
		mem[inst.dest] += mem[inst.src];
		break;
	case '-':
		mem[inst.dest] -= mem[inst.src];
		break;
	case '[':
		if (inst.dest > cur) {
			fprintf(stderr,
				"FATAL:	Invalid jump distance, too far back at "
				"instruction: %lu\n",
				cur + 1);
		}
		if (mem[inst.src]) {
			cur -= inst.dest;
		}
		break;
	case ']':
		if (mem[inst.src]) {
			cur += inst.dest;
		}
		break;
	case '=':
		mem[inst.dest] = (mem[inst.src] == mem[inst.dest]) ? 1 : 0;
		break;
	case '<':
		putc(mem[inst.src], stdout);
		break;
	case '>':
		for (;;) {
			c = getc(stdin);
			if (c == '\n') continue;
			mem[inst.dest] = c;
			break;
		}
		break;
	default:
		printf("Uknown Instruction: %c\n", inst.op);
		exit(EXIT_FAILURE);
		break;
	}
}
u8 parse_hex(char c[HEX_SIZE])
{
	u8 ret;

	ret = c[0] - ((c[0] >= 'A') ? 0x37 : 0x30);
	ret <<= 4;
	ret += c[1] - ((c[1] >= 'A') ? 0x37 : 0x30);

	return ret;
}
