#ifndef GAME_HISTORY_QUEUE_H
#define GAME_HISTORY_QUEUE_H

#include "shared/bt_span_1000_code_800d1ad0.h"

struct InlineBuffer;

void historyInit(void);
float historyDistanceLimit(void);
struct InlineBuffer *historyInitBuffer(struct InlineBuffer *buffer);
s32 historyAt(U16HistoryQueue *ring, u16 index);
u16 historyPeekLast(U16HistoryQueue *queue);
void historyCheckBlocked(U16HistoryQueue *queue);
s32 meshPathStepCell(U16HistoryQueue *queue, struct PolygonPoint *from, struct PolygonPoint *to, u8 stopBlocked, s32 known);

#endif
