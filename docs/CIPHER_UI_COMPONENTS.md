# Cipher UI component specification

| Component | Appearance and interaction |
|---|---|
| Navigation rail | 208 logical pixels, panel/token border, brand mark, direct destinations, categorized command groups; active red edge and selected fill; disabled labels |
| Dedicated action page | Context-sensitive command buttons, checked states, disabled actions, consistent Return and keyboard navigation; no sidebar dropdowns |
| Fullscreen controls | Menu/Resume and Home at the upper-right; auto-hide after pointer inactivity, reappear on motion or upper-right hover; excluded from displayed game captures |
| Primary button | Red fill and readable light text; neutral uses field and border; disabled cannot activate |
| Library tile | Responsive grid or list; cover fitted without distortion, mapper and title metadata, independent favourite indicator |
| Artwork strip | Fixed cartridge/title/four screenshot slots; missing slots empty, absent title shares its position with cartridge, extra screenshots rotate; click opens viewer |
| Artwork manager | Separate game box, cartridge, title and screenshots categories; previous/next, screenshot reordering, explicit removal; imports are local only |
| Confirmation | Modal replacement/removal decision; Cancel is initially selected; no change until confirmed |
| Preferences | Category list and persistent options; folder management and artwork rotation under Game Library; firmware under Firmware |
| Status | Session running/suspended/no ROM, exact operational toasts and status data; preserve manual pause and input capture semantics |
