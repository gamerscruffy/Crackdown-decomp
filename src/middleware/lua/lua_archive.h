/* Not part of the Lua release: the game's serialized Lua script archive, read by lauxlib.c
 * (getArchive, luaL_findarchive, luaL_loadarchive). Names are ours (taken from the Crackdown 2 decomp,
 * which has the same extension); retail matches the layout: a count followed by 0x110-byte records
 * (name, FNV-1 hash of the lowercased name at 0x104, payload offset/size at 0x108/0x10C), payload after.
 */
#ifndef lua_archive_h
#define lua_archive_h

typedef struct lua_ArchiveEntry {
  char filename[260];
  unsigned int hash;
  unsigned int offset;
  unsigned int size;
} lua_ArchiveEntry;

typedef struct lua_Archive {
  int count;
  lua_ArchiveEntry entries[1];  /* variable length */
} lua_Archive;

/* reader state for one archived file: the remaining payload range, copied through a 512-byte buffer */
typedef struct lua_ArchiveReader {
  const char *next;
  const char *end;
  char buffer[512];
} lua_ArchiveReader;

#endif
