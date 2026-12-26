/*
 * This file is part of mpv.
 *
 * mpv is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * mpv is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with mpv.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "libmpv_common.h"

int main(int argc, char *argv[])
{
    if (argc != 3)
        return 1;

    ctx = mpv_create();
    if (!ctx)
        return 1;
    atexit(exit_cleanup);

    set_property_string("pause", "yes");
    initialize();

    const char *cmd[] = {"loadfile", argv[1], NULL};
    command(cmd);
    while (true) {
        switch (wrap_wait_event()->event_id) {
        case MPV_EVENT_PLAYBACK_RESTART:
            check_string("video-params/primaries", argv[2]);
            return 0;
        case MPV_EVENT_END_FILE:
        case MPV_EVENT_SHUTDOWN:
            fail("Playback ended before the first frame\n");
        }
    }
}
