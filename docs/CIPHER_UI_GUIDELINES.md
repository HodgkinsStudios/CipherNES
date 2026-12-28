# Cipher interface guidelines

- One persistent navigation rail on windowed desktop pages and during windowed emulation. On fullscreen gameplay, keep the game unobstructed except for the compact Menu and Home controls; reveal the rail only on demand. The Home control suspends the current session without unloading it.
- Prefer Home for session actions, Game Library for local collection browsing, Preferences for persistent setup, and the appropriate direct screen for session operations. Dedicated action pages use the same command handlers and state as the underlying features.
- Use a consistent charcoal/red palette; never encode state by hue alone. Prefer familiar plain-language labels, clear focus and visible disabled states. Keep the main game viewport and emulated pixels independent of chrome.
- Keep keyboard operation available: Ctrl+F1 opens the sidebar, Ctrl+H returns Home, arrows/Enter navigate commands, Escape dismisses the fullscreen sidebar or returns from a specialist page. A held host activation input must not become an emulator input when returning.
- Use exact payload SHA-256 for ROM-specific media, metadata and favourites. Keep file paths and imported artwork local, never download covers automatically, and never make destructive changes to original user files.
- Avoid artificial artwork placeholders for optional title, cartridge and screenshot slots. Use consistent thumbnail positions, preserve aspect ratio and let the user inspect all images in the viewer.
- Confirm replacement or removal of artwork. Use atomic writes, bounded image decoding and bounded thumbnail caches.
- Preserve existing configurations, game saves, state files, and ROM loading behavior. Treat accuracy and performance gates independently from frontend visual changes.
