// Copy to secrets.h and fill in. secrets.h is gitignored.
#pragma once
#define SPOTIFY_CLIENT_ID     "your-client-id"
#define SPOTIFY_CLIENT_SECRET "your-client-secret"
// Wi-Fi is set up on the DeskPlayer-Setup hotspot, and Spotify accounts at
// http://deskplayer.local. To skip signing in, flash once with SPOTIFY_REFRESH_TOKEN
// defined here; it becomes the first account, so you can remove it again afterwards.
// Free key from https://getsongbpm.com/api; leave out to play the GIF at its own speed
// #define GETSONGBPM_API_KEY    "your-getsongbpm-key"
