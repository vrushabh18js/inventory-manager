/*  src/inventory.c
 *  Pure-C data layer: binary file storage via fread / fwrite / fseek.
 *  File layout: sequential Item records, each sizeof(Item) bytes.
 */

#include "inventory.h"

#include <stdio.h>
#include <string.h>

#define DB_FILE "inventory.dat"

/* ─── internal helpers ──────────────────────────────────────────────────────── */

/* Open the database file.  mode follows fopen() conventions. */
static FILE *open_db(const char *mode)
{
    return fopen(DB_FILE, mode);
}

/* Return the byte offset of record with the given id, or -1 if not found.
 * Searches the already-open file from position 0. */
static long find_record_offset(FILE *fp, int id)
{
    Item tmp;
    rewind(fp);
    long offset = 0;
    while (fread(&tmp, sizeof(Item), 1, fp) == 1) {
        if (tmp.id == id)
            return offset;
        offset += (long)sizeof(Item);
    }
    return -1L;
}

/* ─── public API ────────────────────────────────────────────────────────────── */

int add_item(const Item *item)
{
    if (!item) return 0;

    /* Check for duplicate id ------------------------------------------------ */
    FILE *fp = open_db("rb");           /* may not exist yet – that is fine   */
    if (fp) {
        Item tmp;
        rewind(fp);
        while (fread(&tmp, sizeof(Item), 1, fp) == 1) {
            if (tmp.id == item->id && !tmp.is_deleted) {
                fclose(fp);
                return 0;               /* duplicate active id                */
            }
        }
        fclose(fp);
    }

    /* Append the new record ------------------------------------------------- */
    fp = open_db("ab");
    if (!fp) return 0;

    int ok = (fwrite(item, sizeof(Item), 1, fp) == 1);
    fclose(fp);
    return ok;
}

int get_item(int id, Item *out)
{
    if (!out) return 0;

    FILE *fp = open_db("rb");
    if (!fp) return 0;

    long offset = find_record_offset(fp, id);
    if (offset < 0) { fclose(fp); return 0; }

    /* Re-read the record we landed on --------------------------------------- */
    fseek(fp, offset, SEEK_SET);
    Item tmp;
    if (fread(&tmp, sizeof(Item), 1, fp) != 1 || tmp.is_deleted) {
        fclose(fp);
        return 0;
    }

    *out = tmp;
    fclose(fp);
    return 1;
}

int update_item(int id, const Item *updated)
{
    if (!updated) return 0;

    /* Open for read+write without truncation -------------------------------- */
    FILE *fp = open_db("r+b");
    if (!fp) return 0;

    long offset = find_record_offset(fp, id);
    if (offset < 0) { fclose(fp); return 0; }

    fseek(fp, offset, SEEK_SET);
    Item existing;
    if (fread(&existing, sizeof(Item), 1, fp) != 1 || existing.is_deleted) {
        fclose(fp);
        return 0;
    }

    /* Build the merged record (keep original id, overwrite the rest) -------- */
    Item merged = *updated;
    merged.id         = id;           /* id must not change                   */
    merged.is_deleted = 0;

    fseek(fp, offset, SEEK_SET);
    int ok = (fwrite(&merged, sizeof(Item), 1, fp) == 1);
    fflush(fp);
    fclose(fp);
    return ok;
}

int delete_item(int id)
{
    FILE *fp = open_db("r+b");
    if (!fp) return 0;

    long offset = find_record_offset(fp, id);
    if (offset < 0) { fclose(fp); return 0; }

    fseek(fp, offset, SEEK_SET);
    Item tmp;
    if (fread(&tmp, sizeof(Item), 1, fp) != 1 || tmp.is_deleted) {
        fclose(fp);
        return 0;
    }

    tmp.is_deleted = 1;
    fseek(fp, offset, SEEK_SET);
    int ok = (fwrite(&tmp, sizeof(Item), 1, fp) == 1);
    fflush(fp);
    fclose(fp);
    return ok;
}

int list_items(Item *buffer, int max_items)
{
    if (!buffer || max_items <= 0) return 0;

    FILE *fp = open_db("rb");
    if (!fp) return 0;              /* no file yet → zero items              */

    int count = 0;
    Item tmp;
    rewind(fp);
    while (count < max_items && fread(&tmp, sizeof(Item), 1, fp) == 1) {
        if (!tmp.is_deleted)
            buffer[count++] = tmp;
    }
    fclose(fp);
    return count;
}
