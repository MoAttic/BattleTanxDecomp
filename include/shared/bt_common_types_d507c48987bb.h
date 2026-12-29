#ifndef SHARED_BT_COMMON_TYPES_D507C48987BB_H
#define SHARED_BT_COMMON_TYPES_D507C48987BB_H
struct QueryResult;

struct QueryResult { int next; int serial; int kind; void *object; };





struct CommandQueue;

struct CommandQueue {
    int field_0;
};


struct QueryBox;

/* A rectangle on the ground: a point, the edges around it, the heading it is turned by and the radius that holds it. */
struct QueryBox {
    short flags;
    short x;
    short z;
    short minX;
    short maxX;
    short minZ;
    short maxZ;
    short radius;
    short heading;
};


struct QueryBox;

typedef struct QueryBox QueryBox;
typedef struct QueryBox AreaBox;











#endif
