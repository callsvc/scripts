#include <stdio.h>
#include <inttypes.h>
#include <capstone/capstone.h>

int main(int argc, char **argv) {
    if (argc < 2)
        return -1;
    FILE *file = fopen(argv[1], "rb");

    if (!file)
        return -1;

    fseek(file, 0, SEEK_END);
    size_t code_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    unsigned char *arm64_code = malloc(code_size);
    fread(arm64_code, code_size, 1, file);
    fclose(file);

    uint64_t address = 0;

    csh handle;
    cs_insn *insn;
    size_t count;

    if (cs_open(CS_ARCH_ARM64, CS_MODE_ARM, &handle) != CS_ERR_OK) {
        fprintf(stderr, "failed to initialize Capstone engine\n");
        return -1;
    }

    cs_option(handle, CS_OPT_DETAIL, CS_OPT_ON);
    cs_option(handle, CS_OPT_SKIPDATA, CS_OPT_ON);

    count = cs_disasm(handle, arm64_code, code_size, address, 0, &insn);
    free(arm64_code);

    size_t skip = argc > 2 ? strtoul(argv[2], nullptr, 0) : 0;
    size_t n_count = argc > 3 ? strtoul(argv[3], nullptr, 0) : count;

    if (n_count + skip > count)
        n_count = count - skip;

    if (count > 0) {
        for (size_t i = skip; i < skip + n_count; i++) {
            printf("0x%"PRIx64":\t%s\t\t%s\n", insn[i].address, insn[i].mnemonic, insn[i].op_str);
        }

        cs_free(insn, count);
    } else {
        fprintf(stderr, "failed to disassemble the code (error code: %u)\n", cs_errno(handle));
    }

    cs_close(&handle);

    return 0;
}

