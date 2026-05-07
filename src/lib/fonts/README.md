- Font files generated using https://rop.nl/truetype2gfx/
- Fonts are taken from https://www.nerdfonts.com/


If you are going to use your font in more than one display, add at the
beginning and the end:

```(c++)
#ifndef UNIQUE_FONT_NAME
#define
...
WHOLE FILE CONTENTS GOES HERE
...
#endif  // UNIQUE_FONT_NAME
```