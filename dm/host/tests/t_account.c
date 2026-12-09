// account::GetUserId copies the Uid of any handle, as the SDK's accessor does: the host's own handles and handles a game built itself, whatever their third word.
#include "../hle_account.c"
#include <assert.h>
#include <stdio.h>
#include <string.h>

void hle_signal_system_event(void *g) { (void)g; }
void dm_applet_enter(const char *name) { (void)name; }
void dm_applet_leave(void) {}

int main(void) {
    UserHandle h; Uid out;
    assert(h_acc_TryOpenPre(&h));
    assert(h_acc_GetUserId(&out, &h) == RES_OK);
    assert(!memcmp(&out, &k_uid, sizeof out));
    // A handle the game built: EA SPORTS FC 27's second controller passes third word 0x2, the FC 26 patch reports 8
    const uint64_t third[] = {2, 8, 0, UINT64_MAX};
    for (unsigned i = 0; i < sizeof third / sizeof third[0]; i++) {
        h = (UserHandle){{0x7012222b20, 0x400000001, third[i]}};
        assert(h_acc_GetUserId(&out, &h) == RES_OK);
        assert(out.v[0] == 0x7012222b20 && out.v[1] == 0x400000001);
        assert(h.v[2] == third[i]);
        h.v[0] = h.v[1] = 0;
        assert(h_acc_GetUserId(&out, &h) == RES_OK);
        assert(out.v[0] == 0 && out.v[1] == 0);
    }
    // Diablo III's second local player excludes player 1's only user and enables Skip.
    // The selector must succeed with InvalidUid so GamerProfile signs player 2 in as a guest.
    uint8_t selection[0x88] = {0};
    memcpy(selection, &k_uid, sizeof k_uid);  // the sole user is already signed in
    selection[0x82] = 1;                      // showSkipButton (0x80 is isSkipEnabled)
    out = (Uid){{1, 1}};
    assert(h_acc_ShowSel(&out, selection) == RES_OK);
    assert(out.v[0] == 0 && out.v[1] == 0);
    selection[0x80] = 0;
    out = (Uid){{1, 1}};
    assert(h_acc_ShowSel(&out, selection) == RES_ACC_CANCELLED);
    puts("t_account: OK");
    return 0;
}
