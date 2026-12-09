#include "configs.h"
#include <string.h>
#include "nit-idx.h"
#include "common-funcs.h"
#include "nit-options/nit-add.h"

#define HEADS_PATH ".nit/refs/heads"
#define HEADS_PATH_LEN 15

int cmd_status()
{
    // Check and display the stauts of current repo.
    // TODO: add a func to get the current branch name
    // Current branch is available in HEAD, needs to
    // be read using a fuc that processes that string.

    // Hard-coding branch to master for now
    const char *branch = NULL;
    if (branch == NULL)
    {
        branch = default_branch;
    }
    int result = 0;
    struct stat nit = {0};
    size_t len = strlen(branch);
    char *head = malloc(HEADS_PATH_LEN + len + 1);
    memcpy(head, HEADS_PATH, HEADS_PATH_LEN);
    memcpy(head + HEADS_PATH_LEN + 1, branch, len);

    if (stat(HEADS_PATH, &nit) == 0 && S_ISDIR(nit.st_mode))
    {
        if (stat(head, &nit) == 0 && S_ISREG(nit.st_mode))
        {
            printf("Is initialized, status reading not implemented.\n");
        }
        else
        {
            printf("Current branch '%s' is upto date", branch);
            result = 4;
        }
    }
    else
    {
        printf("Fatal: not a nit repo. Run 'nit init' to initialize a repo.\n");
        result = 3;
    }
    free(head);
    return result;
}

/*  This is a piping method used interally (accessible
    via cli as well) for hashing a file, commit message,
    trees etc. This is needed for further progressing my
    implementation.
*/
int hash_object_cmd(char **argv, int argc)
{
    //  args can be (for now) just --stdin
    if (argc > 1)
    {
        printf(nit_help);
        return -1;
    }
    if (strcmp(argv[0], "--stdin")){

    }
    return 0;
}

/*  Update index is used to add files to a staging area
    We will be using different file modes from git
    10001 : Regular file
    10002 : tree
*/
int cmd_update_index(const char **argv, int argc)
{
    if (argc != 3)
    {
        printf("Invalid function call: update_index_cmd\n");
        return -1;
    }
    if (!initialize_index())
    {
        return -5;
    }
    struct stat st = {0};
    if (stat(argv[2], &st) != 0)
    {
        printf("file '%s' doesn't exist.\n", argv[2]);
        return 2;
    }
    struct nit_idx_entry ie, ie_lookup;
    ie.type = atoi(argv[1]);
    ie.mtime = st.st_mtime;
    ie.len = strlen(argv[2]);
    ie.filename = malloc(ie.len + 1);
    memcpy(ie.mode, "NW", 2);
    memcpy(ie.filename, argv[2], ie.len);
    ie.filename[ie.len] = '\0';
    ie.hash = malloc(41);
    if(hash_file(ie.filename, ie.hash)){
        return -1;
    }
    FILE *index = fopen(".nit/index", "r+b");
    if (!index)
    {
        perror(".nit/index");
        return 1;
    }
    struct nit_idx_header h;
    int r;
    if((r = read_idx_header(&h, index)) != 0){
        return r;
    }
    if(index_lookup(index, &ie_lookup, argv[2], h.n_entries)){
        if(!memcmp(ie.hash, ie_lookup.hash, 40)){
            printf("File is up to date\n");
            free_idx_entry(&ie);
            free_idx_entry(&ie_lookup);
            return 1;
        }
        // New mode as updated (modes has to be reset as commit time)
         memcpy(ie.mode, "MD", 2);  // MD for modified
    }
    // fprintf(index, "%s\t%d\t%s\n", argv[1], st.st_mtime, argv[2]);

    if (write_idx_entry(index, &ie) == 0)
    {
        printf("Index updated:\n\t%s    %ld    %ld    %s    %s\n", argv[1], st.st_mtime, strlen(argv[2]),argv[2], ie.hash);
        fclose(index);
        free_idx_entry(&ie);
        return 0;
    }
    fclose(index);
    free(ie.filename);
    return 1;
}

int cmd_index_search(const char **argv, int argc){

    if (argc != 2)
    {
        printf("Invalid function call: update_index_cmd\n");
        return -1;
    }

    FILE *f = fopen(".nit/index", "r+b");
    struct nit_idx_entry e;
    struct nit_idx_header h;
    if(read_idx_header(&h, f) != 0){
        return 2;
    }
    if(index_lookup(f, &e, argv[1], h.n_entries)){
        printf("Entry found:\n\t%d\t%.2s\t%d\t%d\t%s\n", e.type, e.mode, e.mtime, e.len, e.filename);
        return 0;
    }

    printf("File entry not found.\n");
    return 1;
}

int cmd_nit_add(const char **values, int count){

    if(count !=1 ){
        printf("cmd_nit_add: invalid function call.\n");
        return -1;
    }

    return nit_add(values[0]);

}