# Maintaining the UI guide

The [UI Guide](UI_GUIDE.md) is the primary screen-by-screen reference. The [User Guide](USER_GUIDE.md) introduces workflows and links to it; technical documents describe protocol and qualification details.

Every pull request or development update that changes a user-facing control, screen, shortcut, default, availability rule or navigation path must update the applicable UI Guide section in the same change. Update related quick-start and technical links when necessary.

## Review checklist

- Compare the UI guide against the actual sidebar, preference rows, device picker, context menus, session-specific controls and keyboard handlers.
- Document new and renamed controls, removal or relocation of controls, how to activate them, persistence, defaults, compatibility and disabled states.
- Verify relative links and headings, and refresh affected screenshots using original synthetic or authorized test content. Do not distribute game ROMs or firmware in screenshots or documentation packages.
- Record limitations accurately; distinguish host-input tests from verified physical hardware and distinguish host timing from emulated execution.
- Keep the guide readable on GitHub with standard Markdown, useful headings, concise tables and meaningful image alt text.
- Run the relevant UI regression checks and document test scope in qualification evidence.
