# Phoneweight: ESP32 Spotify desk display

A small desk display that shows what's playing on Spotify. It's an ESP32 with a 3.5" touchscreen showing the album art, song title, all artists, a progress bar, and an animated wave. Tap the screen (or press BOOT) to switch to a second page where a GIF dances in time with the song's BPM. It works in landscape or portrait, and shows a clock when nothing is playing.

Wi-Fi and Spotify are both set up from your phone, so neither needs to be compiled into the firmware. The board remembers up to 5 Wi-Fi networks and up to 5 Spotify accounts, and everything else is changed from a settings page at `http://deskplayer.local`.

BPM data provided by [ReccoBeats](https://reccobeats.com) and [GetSongBPM](https://getsongbpm.com).

## Contents

- [Hardware](#hardware)
- [1. Install the tools](#1-install-the-tools)
- [2. Create a Spotify app](#2-create-a-spotify-app)
- [3. Fill in secrets.h and upload](#3-fill-in-secretsh-and-upload)
- [4. Connect Wi-Fi and Spotify from your phone](#4-connect-wi-fi-and-spotify-from-your-phone)
- [Using the display](#using-the-display)
- [Settings page](#settings-page)
- [More than one Spotify account](#more-than-one-spotify-account)
- [Where to update things](#where-to-update-things)
- [Using your own GIF](#using-your-own-gif)
- [Advanced: paste a refresh token directly](#advanced-paste-a-refresh-token-directly)
- [Troubleshooting](#troubleshooting)

## Hardware

- ESP32 DevKit (ESP32-WROOM-32, CP2102 USB)
- 3.5" 480x320 SPI TFT, ILI9488 with XPT2046 touch (board marked KMRTM35018-SPI)

| Display pin | ESP32 |
|---|---|
| VCC, LED | 3V3 |
| GND | GND |
| CS | GPIO 15 |
| RESET | GPIO 4 |
| DC/RS | GPIO 2 |
| SDI (MOSI) | GPIO 23 |
| SCK | GPIO 18 |
| SDO (MISO) | not connected |
| T_CLK | GPIO 18 |
| T_DIN | GPIO 23 |
| T_DO | GPIO 19 |
| T_CS | GPIO 21 |

## 1. Install the tools

On a Mac:

```sh
brew install arduino-cli
arduino-cli config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32
arduino-cli lib install ArduinoJson TJpg_Decoder TFT_eSPI AnimatedGIF WiFiManager
cp tft_config/User_Setup.h ~/Documents/Arduino/libraries/TFT_eSPI/User_Setup.h
cp SpotifyDesk/secrets.example.h SpotifyDesk/secrets.h
```

`secrets.h` holds your keys and is gitignored, so it never gets pushed.

## 2. Create a Spotify app

The display reads your playback through the Spotify Web API, which needs an app registered on your account.

1. Go to the [Spotify Developer Dashboard](https://developer.spotify.com/dashboard) and log in.
2. Click **Create app**. Any name and description works.
3. Under **Redirect URIs**, add exactly `https://natung15.github.io/Phoneweight/callback.html`. This is `docs/callback.html` on GitHub Pages: after you tap **Agree**, it sends you back to the display on your Wi-Fi. If you fork the repo, host `docs/callback.html` on your own GitHub Pages and change `SPOTIFY_REDIRECT` in `SpotifyDesk/SpotifyDesk.ino` to match.
4. Under **Which API/SDKs are you planning to use?**, tick **Web API**, then save.
5. Open the app's **Settings** and copy the **Client ID** and **Client secret**.

## 3. Fill in secrets.h and upload

Edit `SpotifyDesk/secrets.h`:

```c
#define SPOTIFY_CLIENT_ID     "your-client-id"
#define SPOTIFY_CLIENT_SECRET "your-client-secret"
// Optional: a free key from https://getsongbpm.com/api, used when ReccoBeats doesn't know a song
// #define GETSONGBPM_API_KEY "your-getsongbpm-key"
```

Plug in the ESP32 and upload:

```sh
arduino-cli compile --upload -p /dev/cu.usbserial-0001 \
  --fqbn esp32:esp32:esp32:PartitionScheme=huge_app SpotifyDesk
```

Run `arduino-cli board list` if your port has a different name. If the upload hangs on "Connecting...", hold BOOT and tap EN.

## 4. Connect Wi-Fi and Spotify from your phone

Setup has two parts. First Wi-Fi, on the display's own hotspot. Then Spotify, on a page the display serves on your Wi-Fi at `http://deskplayer.local`. Spotify sign-in can't happen on the hotspot, because your phone has no internet while it's connected to it.

**Wi-Fi**

1. After the upload, the display says **"Connect to DeskPlayer-Setup on your phone"**.
2. On your phone, go to **Settings → Wi-Fi** and join **DeskPlayer-Setup**. It has no password.
3. A setup page pops up. If it doesn't, open a browser and go to **192.168.4.1**.
4. Tap **Configure WiFi**, pick your network, enter its password and tap **Save**. The network must be 2.4 GHz, because the ESP32 can't use 5 GHz. The phone page stays on "Saving credentials", which is normal.
5. The display shows **Connected**, and your phone goes back to your normal Wi-Fi.

**Spotify**

1. The display says **"Sign in to Spotify"** and shows a QR code and an address like `192.168.1.50`. It stays on this screen until someone signs in.
2. On your phone, on the same Wi-Fi as the display, scan the QR code or open that address in Safari or Chrome. `http://deskplayer.local` usually works too.
3. Tap **Sign in to Spotify**, log in and tap **Agree**.
4. You're sent straight back to the display's page, which says **Done**, and the display switches to the now-playing screen. Play something on Spotify and it shows up within a few seconds.

- **If you land on an "Almost done" page instead:** your phone couldn't reach the display. Check it's on the same Wi-Fi, then tap **try again**. Or copy the text in the box, go back to the display's page, open **Didn't come back?**, paste it and tap **Finish**.
- **If sign-in fails:** the page shows what went wrong. Tap **Sign in to Spotify** again, because sign-in codes expire after a few minutes.
- **If nobody finishes Wi-Fi setup within 3 minutes:** the board restarts and tries again.

## Using the display

| What | How |
|---|---|
| Switch pages | Tap the screen, or press **BOOT** briefly. It goes now playing → GIF page → now playing in the other orientation → GIF page, and round again. Turn off **Button flips orientation** in settings to stay in one orientation. |
| Find the settings page | **Hold BOOT for 1.5 seconds** while it's running. The screen shows **"Settings"** with a QR code and the address. Press BOOT or tap the screen to go back. |
| Add a Wi-Fi network | Press **EN**, then **hold BOOT for 1 second** while the screen says "Hold BOOT now to add a Wi-Fi network", then set up Wi-Fi as in step 4. Tap **Exit** on the setup page to keep the current network instead. |
| Restart | Press **EN** |

- **Saved networks:** the board keeps up to 5 Wi-Fi networks and joins whichever one is in range. Adding a sixth drops the oldest.
- **Adding a network:** your saved networks and Spotify accounts are kept.
- **Idle clock:** after 5 minutes paused, or when nothing is playing, the display shows the time and date. It goes back to the song as soon as something plays.
- **The settings page is always on:** anyone on the same Wi-Fi can open `http://deskplayer.local` and change settings or switch accounts, without touching the display.
- **Avoid:** holding BOOT *while* pressing EN or plugging in. That puts the board into flashing mode, and the screen freezes until you press EN again.

## Settings page

Open `http://deskplayer.local` (or the address shown when you hold BOOT) on a phone on the same Wi-Fi. Changes save as soon as you tap them, show on the display straight away, and are kept after a restart.

| Section | Settings |
|---|---|
| **Spotify accounts** | The signed-in accounts, with **Use** and **Remove**, **+ Add account**, and **Auto-switch accounts**. See [below](#more-than-one-spotify-account). |
| **Display** | Orientation (landscape or portrait), which page to start on, and whether the button also flips orientation. |
| **Now playing** | Scrolling long titles (otherwise they're cut off), the progress bar (landscape only), the album colour background, and the sound wave. |
| **Dancing GIF** | Dance to the beat. Turn it off to play the GIF at its own speed. |
| **When idle** | The clock, 12- or 24-hour time, and the time zone. Daylight saving changes by itself. |
| **Wi-Fi** | Saved networks, with **Forget**. A forgotten network stops being used after the next restart. |
| **Device** | The display's address, and **Restart**. |

## More than one Spotify account

The display keeps up to 5 Spotify accounts signed in and shows one at a time.

- **Add one:** on the settings page, tap **+ Add account** and sign in as in [step 4](#4-connect-wi-fi-and-spotify-from-your-phone). Signing in again with an account that's already there just updates it.
- **Switch:** tap **Use** next to the account. **On screen** marks the one being shown.
- **Auto-switch:** with **Auto-switch accounts** on, when the shown account stops playing, the display checks the others about every 15 seconds and switches to whichever one starts playing.
- **Remove:** tap **Remove**. Removing the last one takes the display back to the sign-in screen.

Each account has to be added to your Spotify app first. See [Letting someone else use it](#letting-someone-else-use-it-with-their-own-spotify-account).

## Where to update things

| To change... | Update it here |
|---|---|
| **Wi-Fi network** | On the display: hold BOOT at startup and add the network from your phone (see above). No re-upload needed. |
| **Which Spotify account it shows** | The [settings page](#settings-page): **Use**, **+ Add account** or **Auto-switch accounts**. No re-upload needed. |
| **Orientation, clock, and what's shown** | The [settings page](#settings-page). No re-upload needed. |
| **Who is allowed to use your Spotify app** | [Spotify Developer Dashboard](https://developer.spotify.com/dashboard) → your app → **User Management**. See below. |
| **Spotify Client ID or secret** | `SpotifyDesk/secrets.h`, then upload again ([step 3](#3-fill-in-secretsh-and-upload)). |
| **GetSongBPM key** | `SpotifyDesk/secrets.h`, then upload again. |
| **Dancing GIF** | See [Using your own GIF](#using-your-own-gif), then upload again. |
| **Screen upside down** | `LANDSCAPE_ROTATION` (use `3` instead of `1`) or `PORTRAIT_ROTATION` (use `0` instead of `2`) in `SpotifyDesk/SpotifyDesk.ino`, then upload again. |
| **Time zones in the list** | `TIME_ZONES` in `SpotifyDesk/SpotifyDesk.ino`, then upload again. |
| **Wiring or display driver** | `tft_config/User_Setup.h`, then copy it into the TFT_eSPI library folder again ([step 1](#1-install-the-tools)). |

### Letting someone else use it with their own Spotify account

A new Spotify app starts in **development mode**, where only accounts you've approved can use it. For a display to show someone else's music:

1. In the [Spotify Developer Dashboard](https://developer.spotify.com/dashboard), open your app → **User Management**.
2. Add their name and **the email address on their Spotify account**.
3. On the display's [settings page](#settings-page), they tap **+ Add account** and sign in with their own account. On a new display, they follow [step 4](#4-connect-wi-fi-and-spotify-from-your-phone) instead.

If you skip step 2, they can log in, but Spotify blocks the app from reading their playback.

Development mode allows only a small number of users, and making an app public ("extended quota") is limited to registered businesses with a large user base. For a few friends and family, development mode works fine. Check your app's dashboard for Spotify's current limits.

## Using your own GIF

```sh
python3 tools/gif2h.py your.gif --beats 4
```

`--beats` is how many beats one loop of the GIF lasts: a single bounce is 1, and a left-right-left-right step is 4. The display stretches the loop to match the current song's tempo, and fills the page behind the GIF with the GIF's corner colour. Upload again afterwards.

## Advanced: paste a refresh token directly

The **Didn't come back?** box on the Spotify sign-in page also accepts a plain refresh token, which you can make without the display:

1. Open this link with `YOUR_CLIENT_ID` filled in, sign in and tap **Agree**:

   ```
   https://accounts.spotify.com/authorize?client_id=YOUR_CLIENT_ID&response_type=code&redirect_uri=https%3A%2F%2Fnatung15.github.io%2FPhoneweight%2Fcallback.html&scope=user-read-currently-playing
   ```

2. It lands on an "Almost done" page. Copy the value after `code=` from the address in its box.
3. Within a few minutes, run:

   ```sh
   curl -X POST https://accounts.spotify.com/api/token \
     -u YOUR_CLIENT_ID:YOUR_CLIENT_SECRET \
     -d grant_type=authorization_code -d code=THE_CODE \
     -d redirect_uri=https://natung15.github.io/Phoneweight/callback.html
   ```

4. On the settings page, tap **+ Add account**, open **Didn't come back?**, paste the reply's `refresh_token` value and tap **Finish**.

## Troubleshooting

- **Stuck on "Connecting to Wi-Fi..." for over a minute:** the saved networks can't be reached. Wait for the setup screen, or hold BOOT at startup to add a network.
- **Says "Connected" but no music appears:** make sure something is actually playing. If it still doesn't show, the account may not be in **User Management**. Add it there, then sign in again at `http://deskplayer.local`.
- **"Spotify sign-in failed":** the sign-in code was old or already used. Tap **Sign in to Spotify** again.
- **"This display already has 5 accounts":** remove one on the settings page, then sign in again.
- **Shows a clock instead of the song:** nothing has played for 5 minutes. Play something, or turn off **Show a clock** on the settings page.
- **Clock shows the wrong time:** pick your time zone on the settings page. The time comes from the internet, so the clock appears a few seconds after Wi-Fi connects.
- **The settings page address won't open:** make sure your phone is on the same Wi-Fi as the display, not DeskPlayer-Setup or mobile data. Type the number address shown on the display if `deskplayer.local` doesn't work.
- **DeskPlayer-Setup doesn't show on your phone:** press EN and wait for the setup screen. The hotspot only runs while that screen is showing.
- **Board keeps restarting on a weak USB port:** use a better cable or a powered hub. The firmware already lowers Wi-Fi transmit power to reduce brownouts.
