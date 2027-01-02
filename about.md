# Stream Chat Overlay

Shows your **YouTube live chat** on screen while you play, so you can read your viewers without leaving the game.

**iOS only.** On Windows, Android and Mac, other options already exist.

## Setup

You need your own free YouTube API key. Do this once, ideally on a computer, but a phone browser works too.

1. Go to console.cloud.google.com and sign in with any Google account.
2. If you see a "Try Google Cloud for free" screen asking for payment details, that is the free trial and it is not needed for the API key. Close it and continue below.
3. Create a project: tap the project picker at the top, then **New project**, give it any name, and tap **Create**. Make sure it is selected.
4. Open the **API Library**, search for **YouTube Data API v3**, open it, and tap **Enable**. If it says **Manage**, it is already enabled.
5. Go to **APIs & Services**, then **Credentials**.
6. Tap **Create credentials**, then **API key**. On a phone this button can be hidden behind the three-dot menu next to the page title. Ignore the "Configure consent screen" warning, it is not needed.
7. For application restrictions choose **None**. For API restrictions choose **Restrict key** and pick **YouTube Data API v3**.
8. Copy the key. It starts with `AIza`. Then in a level, pause, tap **Chat**, and tap **Paste Key**. You can also type it into **YouTube API Key** in this mod's settings.

Do not share your key with anyone.

## Using it

1. Start your YouTube live stream.
2. Copy your stream's link. In a level, pause, tap **Chat**, and tap **Paste ID**. It pulls the video ID out of the link for you. You can also type the ID into **Live Stream Video ID** in the settings, but it is case-sensitive.
3. Enter a level. The chat box appears in the bottom-left corner.

You need to change the video ID for every new stream.

## Moving and resizing the chat box

1. Pause the level and tap the **Chat** button in the bottom-right corner.
2. Drag with one finger to move the chat box.
3. Pinch with two fingers to make it bigger or smaller.
4. Tap **Confirm** to keep the changes, or **Cancel** to leave things as they were.

The same screen has **Paste Key** and **Paste ID** buttons that save whatever you last copied. Restart the level afterwards so the chat connects.

## Settings

- **Max Lines**: how many chat lines are shown. Wrapped lines count separately.
- **Characters Per Line**: long messages wrap onto the next line with a hyphen after this many characters.
- **Opacity**: how see-through the text is.
- **Text Size**: how big the text is. Pinching in the pause menu changes this too.

## Good to know

- The mod only reads chat while you are inside a level.
- It checks for new messages about every 5 seconds or more.
- The free YouTube quota is limited each day, so very long sessions can use it up. Chat stops until the quota resets.
- Status messages like "Connected!" or an error code show in the chat box.
