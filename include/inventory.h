#ifndef INVENTORY_H
#define INVENTORY_H

#ifdef __cplusplus
extern "C" {
#endif

/* ─── Item record ──────────────────────────────────────────────────────────── */
typedef struct {
    int   id;
    char  name[40];
    int   quantity;
    float price;
    int   is_deleted;   /* 0 = active, 1 = soft-deleted */
} Item;

/* ─── C backend API ────────────────────────────────────────────────────────── */

/**
 * add_item    – append a new item to the binary store.
 *               Returns 1 on success, 0 if id already exists or I/O error.
 */
int add_item(const Item *item);

/**
 * get_item    – load one active item by id into *out.
 *               Returns 1 on success, 0 if not found / deleted.
 */
int get_item(int id, Item *out);

/**
 * update_item – overwrite the record that matches id with *updated.
 *               Returns 1 on success, 0 if not found.
 */
int update_item(int id, const Item *updated);

/**
 * delete_item – soft-delete: sets is_deleted = 1 for the given id.
 *               Returns 1 on success, 0 if not found.
 */
int delete_item(int id);

/**
 * list_items  – copy up to max_items active records into buffer[].
 *               Returns the number of items copied.
 */
int list_items(Item *buffer, int max_items);

#ifdef __cplusplus
}
#endif

#endif /* INVENTORY_H */
