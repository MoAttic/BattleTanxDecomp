#ifndef BT_NAVIGATION_MESH_H
#define BT_NAVIGATION_MESH_H
#include "shared/bt_span_1000_code_80091a60.h"
typedef struct MeshCorner { u16 vertex; u16 neighbor; } MeshCorner;
/* A triangle of the mesh. A neighbor is the corner on the other side of the edge: three times its cell and the side. */
typedef struct MeshCell { MeshCorner corners[3]; } MeshCell;
typedef struct NavigationMesh {
    u8 *end;
    u8 *section04;
    u16 vertexCount;
    u16 cellCount;
    struct PolygonPoint *vertices;
    MeshCorner *corners;
    MeshCorner *triangles;
    u8 *kinds;
    u8 *enabled;
    s32 loadStage;
} NavigationMesh;
extern NavigationMesh *D_80135834;
#endif
