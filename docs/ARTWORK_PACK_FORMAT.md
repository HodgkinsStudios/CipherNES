# Cipher artwork pack 1.0 (NES)

CipherNES accepts a ZIP containing exactly one root-level, case-sensitive `Map.xml`.
Artwork is locally supplied, never downloaded by the emulator. The manifest binds
each image to the SHA-256 of the exact decoded ROM payload (not the ZIP bytes or
the filename). ROMs and firmware are not included in an artwork pack.

```xml
<?xml version="1.0" encoding="UTF-8"?>
<CipherArtworkPack version="1.0" system="NES" hashAlgorithm="SHA-256">
  <Metadata><Name>Example pack</Name><Author>Pack author</Author></Metadata>
  <Games>
    <Game hash="aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa">
      <Title>Example title (informational)</Title>
      <Image type="GameBox" path="images/box.png"/>
      <Image type="Cartridge" path="images/cartridge.jpg"/>
      <Image type="TitleScreen" path="images/title.webp"/>
      <Image type="Screenshot" path="images/screenshot1.png" order="1"/>
      <Image type="Screenshot" path="images/screenshot2.png" order="2"/>
    </Game>
  </Games>
</CipherArtworkPack>
```

The example hash is a placeholder. `GameBox`, `Cartridge`, and `TitleScreen`
are singletons per ROM. `Screenshot` is repeatable; identical decoded-file
bytes are deduplicated. Optional positive screenshot `order` determines the
order within a pack; entries without order follow declared entries. Optional
`sha256` is the SHA-256 of the image file bytes. Hashes are case-insensitive;
paths are case-sensitive and must be relative ZIP member names using slash
separators. Pack names, titles and author fields are informational.

Choose Preferences > Artwork > Import image ZIP. Existing singleton media is
kept unless the explicit replacement option is chosen. Screenshots append to
existing screenshot order without duplicates. All entries are validated before
the first artwork write. A failed destination write can leave earlier
successfully imported entries intact; the report lists them. All writes use the
existing atomic artwork store. Nothing is extracted using a ZIP member name.

Headless interface (no display or audio needed):

```sh
CipherNES --validate-artwork-pack artwork.zip
CipherNES --import-artwork-pack artwork.zip --dry-run
CipherNES --import-artwork-pack artwork.zip --artwork-conflict=skip
CipherNES --import-artwork-pack artwork.zip --artwork-conflict=replace --artwork-report=report.txt
```

Exit statuses: 0 success, 2 command usage, 3 rejected pack, 1 runtime/report
failure. Supported image types: PNG, JPEG, WebP, using the existing local
image decoders. The ZIP importer additionally needs libarchive.so.13 and
libxml2.so.2 (loaded only when importing/validating packs). Runtime limits:
256 MiB archive and expanded total, 32 MiB per image, 2 MiB manifest, 10,000
members/images, 512-byte paths; image decoder dimension/pixel limits also apply.
No encrypted members, links, absolute paths, traversal, duplicate case-folded
names, DTDs, external entities or unknown manifest elements/attributes.
Unknown ROM hashes may be imported for later association.

GUI imports run in a worker. The Artwork preferences page shows progress and
allows cancellation. Cancellation during archive/manifest/image validation
does not write artwork; cancellation during the commit phase stops before the
next image and reports any completed writes. After selecting and validating the archive, the importer pauses if singleton artwork already exists. Choose Skip Existing, Replace Existing, or Cancel. No artwork is committed before this decision. Identical screenshots are skipped. The headless replacement policy remains explicit.
