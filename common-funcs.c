#include "configs.h"
#include <openssl/evp.h>
#include<string.h>

const char head_prefix[] = "refs: refs/heads/";
const char default_branch[] = "master";
const char nit_help[] = "Nit help: to be added.\n";
int make_dir(const char *path)
{
    if (mkdir(path, DEFAULT_DIR_C_MODE) == -1 && errno != EEXIST)
    {
        perror("path");
        return -1;
    }
    return 0;
}

int hash_file(char *fname, char *output)
{
    struct stat st;
    if(stat(fname, &st) != 0){
        printf("Failed to read file stat for '%s'\n", fname);
    }
    FILE *f = fopen(fname, "rb");
    if (!f)
    {
        printf("Failed opening file: %s", fname);
        perror("fopen-hash_file");
        return -1;
    }

    EVP_MD_CTX *ctx = EVP_MD_CTX_new();
    EVP_DigestInit_ex(ctx, EVP_sha1(), NULL);

    unsigned char buf[4096];
    size_t n;
    // Hash the filename along with the file contents
    n = strlen(fname);
    memcpy(buf, fname, n);

    n+= snprintf((char *)buf+n, sizeof(buf), "%li", st.st_mtime);

    //n = strlen((char *)buf);
    EVP_DigestUpdate(ctx, buf, n);
    while ((n = fread(buf, 1, sizeof buf, f)) > 0)
    {
        EVP_DigestUpdate(ctx, buf, n);
    }
    fclose(f);

    unsigned char hash[20]; // sha1 hash is 160 bits -> 20 bytes
    if (!output)
    {
        printf("Null pointer passed - hash_file\n");
        return -1;
    }
    unsigned int len = 0;

    EVP_DigestFinal_ex(ctx, hash, &len);
    EVP_MD_CTX_free(ctx);
    for (int i = 0; i < 20; i++)
    {
        sprintf(output + i * 2, "%02x", hash[i]);
    }

    return 0;
}