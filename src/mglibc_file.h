// TODO: MOVETO MGLIBC
#include <alloc/module.h>
#include <string/macros.h>
#include <string/module.h>

typedef struct
{
    bool open;
    FILE* stream;
    int len;
    str path;
} FsRes;

typedef enum
{
    FS_OK,
    FS_INVALID_PATH,
} FsErr;

typedef struct
{
    /* \t \r ' ' */
    bool trim_whitespace;
    /* \n */
    bool trim_nl;
} FileWriteOpt;

static FsRes file_open(str path)
{
    FsRes res = {.path = path};
    res.stream = fopen(path.chars, "r");

    if (res.stream)
    {
        fseek(res.stream, 0, SEEK_END);
        res.len = ftell(res.stream);
        res.open = true;

        fseek(res.stream, 0, SEEK_SET);
    }

    return res;
}

static FsErr file_write(str path, str content)
{
    FILE* file = fopen(path.chars, "w");
    if (!file) return FS_INVALID_PATH;

    fwrite(content.chars, 1, content.len, file);
    fclose(file);

    return FS_OK;
}

static FsErr file_write_opt(str path, str content, FileWriteOpt opt)
{
    FILE* file = fopen(path.chars, "w");
    if (!file) return FS_INVALID_PATH;

    if (opt.trim_whitespace || opt.trim_nl)
    {
        for (int i = 0; i < content.len; i++)
        {
            char c = content.chars[i];

            if (opt.trim_whitespace && (c == ' ' || c == '\r' || c == '\t'))
                continue;
            if (opt.trim_nl && (c == '\n' || c == '\r')) continue;

            fputc(c, file);
        }
    }
    else
    {
        fwrite(content.chars, 1, content.len, file);
    }

    fclose(file);
    return FS_OK;
}

static str file_read_all(str path, StrPoolOptions opt)
{
    FILE* file = fopen(path.chars, "r");

    if (!file)
    {
        // TODO: some ansi coloring would be nice
        str_printc("[ERR] Could not open file '%'", fmt_s(path));
        return (str){};
    }

    str_pool_reset(opt);

    fseek(file, 0, SEEK_END);
    int fileLen = ftell(file);
    fseek(file, 0, SEEK_SET);

    char* srcPtr = pool_use(opt, fileLen);
    str content = {.chars = srcPtr, .len = fileLen};
    fread(srcPtr, 1, fileLen, file);
    fclose(file);

    return content;
}

static void file_close(FsRes res)
{
    // fclose is NOT null safe
    if (res.stream) fclose(res.stream);
}
