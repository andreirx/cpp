# Real-World Applications - LRU Cache

## Real-World Applications

### Asset Preview Cache
Cache recently viewed asset previews.

### Font Cache
Cache recently used fonts.

### Render Cache
Cache recently computed render results.

### Thumbnail Cache
In **Bridge/Lightroom**, cache file thumbnails.

---

## Gaming

### Texture Cache
GPU texture caching using LRU.

### Asset Streaming
Cache recently loaded game assets.

### Level Chunk Cache
Cache recently visited level sections.

### Audio Sample Cache
Cache recently played audio.

---

## Browser Technology

### HTTP Cache
Browser cache eviction policy.

### DNS Cache
Cache recent DNS lookups.

### Image Cache
Cache recently displayed images.

### Service Worker Cache
Offline content caching.

---

## System Libraries

### Page Cache
OS file system page cache.

### TLB Cache
Translation lookaside buffer.

### CPU Cache
L1/L2/L3 cache eviction.

### Buffer Pool
Database buffer management.

---

## Database Systems

### Query Cache
Cache recent query results.

### Index Cache
Cache index pages.

### Connection Pool
Manage database connections.

### Result Set Cache
Cache prepared statement results.

---

## Distributed Systems

### CDN Cache
Content delivery network caching.

### Redis/Memcached
In-memory cache implementation.

### Session Store
User session management.

### API Response Cache
Cache API responses.

---

## Mobile Development

### Memory Management
Cache frequently accessed data.

### Image Loading
Image loading libraries (Glide, Picasso).

### View Recycling
RecyclerView/UITableView caching.

---

## Why This Matters

This is the **classic cache implementation problem**:
- **Hash map + doubly linked list**: O(1) get and put
- **Move to front on access**: Recently used items stay
- **Evict from back on capacity**: Least recently used removed
- **Real-world ubiquity**: Used in virtually every system
- **Interview essential**: Tests design and implementation skills

