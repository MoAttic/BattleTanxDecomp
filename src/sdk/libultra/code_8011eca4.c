#include "include_asm.h"

#include <ultra64.h>
#include "sdk/libultra.h"
#include "game/sys_8011c210.h"

struct ChainNode;













/* callbackSourceCommand -- dispatches a command code on one object: code 3 appends the argument to the
 * object's node list (tail at 0x40, head at 0x3C), code 4 and code 9 set status fields and forward
 * the literal code to the parent's handler at parent+0x8, code 1 replaces the parent pointer, and
 * anything else just forwards the code unchanged. The sh at 0x1A fixes that field as a halfword and
 * the sw stores fix 0x38/0x48 as words; the calls go through jalr, so the handler is a pointer.
 */






int callbackSourceCommand(EnvelopeFilter *self, int cmd, void *arg) {
    switch (cmd) {
    case 3:
        if (self->updateTail != 0) {
            self->updateTail->next = arg;
        } else {
            self->updateHead = arg;
        }
        self->updateTail = arg;
        break;
    case 4:
        self->first = 1;
        self->motion = 0;
        self->volume = 1;
        if (self->filter.input != 0) {
            ((AudioFilter *)self->filter.input)->setParameter(self->filter.input, 4, arg);
        }
        break;
    case 9:
        self->motion = 1;
        if (self->filter.input != 0) {
            ((AudioFilter *)self->filter.input)->setParameter(self->filter.input, 9, arg);
        }
        break;
    case 1:
        self->filter.input = arg;
        break;
    default:
        if (self->filter.input != 0) {
            ((AudioFilter *)self->filter.input)->setParameter(self->filter.input, cmd, arg);
        }
        break;
    }
    return 0;
}

