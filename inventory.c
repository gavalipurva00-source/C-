#include "inventory.h"
#include <stdio.h>
#include <string.h>

/* ---------- helpers ---------- */

static FILE *open_file(const char *mode) {
    return fopen(DATA_FILE, mode);
}

/* Find the file offset of the record with the given id.
   Returns -1 if not found. */
static long find_offset(int id) {
    FILE *f = open_file("rb");
    if (!f) return -1;

    Item tmp;
    long offset = 0;
    while (fread(&tmp, sizeof(Item), 1, f) == 1) {
        if (tmp.id == id) {
            fclose(f);
            return offset;
        }
        offset += (long)sizeof(Item);
    }
    fclose(f);
    return -1;
}

/* ---------- public API ---------- */

int add_item(const Item *item) {
    if (!item || item->id <= 0) return 0;

    /* Reject duplicate IDs */
    if (find_offset(item->id) >= 0) return 0;

    FILE *f = open_file("ab");
    if (!f) {
        /* File may not exist yet – try to create it */
        f = open_file("wb");
        if (!f) return 0;
    }
    int ok = (fwrite(item, sizeof(Item), 1, f) == 1);
    fclose(f);
    return ok;
}

int get_item(int id, Item *out) {
    if (!out) return 0;
    long off = find_offset(id);
    if (off < 0) return 0;

    FILE *f = open_file("rb");
    if (!f) return 0;
    fseek(f, off, SEEK_SET);
    int ok = (fread(out, sizeof(Item), 1, f) == 1);
    fclose(f);

    if (out->is_deleted) return 0;   /* treat as not found */
    return ok;
}

int update_item(int id, const Item *updated) {
    if (!updated) return 0;
    long off = find_offset(id);
    if (off < 0) return 0;

    FILE *f = open_file("r+b");
    if (!f) return 0;
    fseek(f, off, SEEK_SET);
    int ok = (fwrite(updated, sizeof(Item), 1, f) == 1);
    fclose(f);
    return ok;
}

int delete_item(int id) {
    long off = find_offset(id);
    if (off < 0) return 0;

    FILE *f = open_file("r+b");
    if (!f) return 0;
    fseek(f, off, SEEK_SET);

    Item tmp;
    if (fread(&tmp, sizeof(Item), 1, f) != 1) { fclose(f); return 0; }
    if (tmp.is_deleted) { fclose(f); return 0; }

    tmp.is_deleted = 1;
    fseek(f, off, SEEK_SET);
    int ok = (fwrite(&tmp, sizeof(Item), 1, f) == 1);
    fclose(f);
    return ok;
}

int list_items(Item *buffer, int max_items) {
    if (!buffer || max_items <= 0) return 0;

    FILE *f = open_file("rb");
    if (!f) return 0;

    int count = 0;
    Item tmp;
    while (count < max_items && fread(&tmp, sizeof(Item), 1, f) == 1) {
        if (!tmp.is_deleted) {
            buffer[count++] = tmp;
        }
    }
    fclose(f);
    return count;
}
