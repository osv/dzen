# XFT visual integration tests

This suite exercises XFT text and primitive rendering, menu interaction,
positioning and alignment commands, clickable areas, icons, dynamic sizing,
runtime defaults, process lifetime, scrolling, and escaped command markers.

The runner interprets only `## Test:`, supported `###` directives, fenced pipe
data, and reference-image links. All other prose is documentation and is
ignored while executing the tests.

## Test: 1 Color

### Args: -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data

```
hello
wor^fg(#f00)l^fg(#0f0)d
```

![reference](./expected/01-color.png)


## Test: 2 Rects

### Args: -fn  "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data

```
^ib(1)^fg(red)^ro(100x15)^p(-98)^fg(blue)^r(20x10)^fg(orange)^p(3)^r(40x10)^p(4)^fg(darkgreen)^co(12)^p(2)^c(10)
```

![reference](./expected/02-rects.png)

## Test: 3 Menu horizontal

Checks item highlighting as the pointer moves across a horizontal menu.

### Args: -l 4 -m h -fn  "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Mouse: 70,10

Mouse over second the item

### Pipe data

Items for menu, first line is invisible header

```
header
line 1
line 2
line 3
line 4
```

![reference](./expected/03-menu-horizontal-1_initial.png)

### Mouse: 90,11
![reference](./expected/03-menu-horizontal-2_highlight.png)


## Test: 4 Menu vertical

Checks opening, selecting, updating, scrolling, and clearing a vertical menu.

### Args: -l 4 -m -fn  "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data

Add some items to menu

```
header
printf "line 1"
printf "line 2"
printf "line 3"
printf "line 4"
```

Should be visible only header

![reference](./expected/04-menu-0-header.png)

### Crop: 300x150+0+0

### Mouse: 10,10

Mouse over the header to uncollapse menu

![reference](./expected/04-menu-1-unclollapse.png)

### Mouse: 10,61

Mouse over the second item (30 * 2 = 60)

![reference](./expected/04-menu-3-second-item.png)

### Click and check output: 1, line 2

Left mouse button click (1) and check executed command, expected "line 2" 

### Mouse: 10,91

Move over the 3rd item

![reference](./expected/04-menu-4-3rd-item.png)

### Pipe data

Add more lines

```
^tw()Changed Header
printf "line 5"
printf "line 6"
```

Expected scrolled up:

![reference](./expected/04-menu-5-changed-header.png)

### Press key: Up

Scroll up one row:

![reference](./expected/04-menu-6-press-key-up.png)

### Pipe data

Clear slave windown and add one line to slave window

```
^cs()
printf "line 7"
```

![reference](./expected/04-menu-7-clear-slave.png)

## Test: 5 Position

Checks special positioning commands and locked horizontal positioning.

### Args: -l 5 -e onstart=uncollapse -fn "DejaVu Sans Mono:size=10:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data

Not bug but feature:
- Padding after `_TOP` 2px
- `_BOTTOM`: 3px

```
DEF^r(1x16)^r(10x1)^r(1x16)^fg(red)^p(_TOP)^r(1x16)^r(10x1)^r(1x16)Top^r(1x16)^fg(green)^p(_BOTTOM)^p(0;-16)^r(1x16)^r(10x1)^r(1x16)_BOTTOM -16^r(1x16)^fg(#ff0)^p()^r(1x16)^r(10x1)^r(1x16)Reset
TOP: 2px ^r(1x16)^p(_TOP)^fg(red)^r(1x16)
Top 4 vlines^fg(red)^p(_TOP)^r(1x16)^p(_TOP)^r(1x16)^p(_TOP)^r(1x16)^p(_TOP)^r(1x16)
Bottom -16px: 3px: ^r(1x16)^p(_BOTTOM)^p(0;-16)^fg(green)^r(1x16)
Bottom 4 vlines ^fg(green)^p(_BOTTOM)^r(1x16+0-16)^p(_BOTTOM)^r(1x16+0-16)^p(_BOTTOM)^r(1x16+0-16)^p(_BOTTOM)^r(1x16+0-16)
_LOCK_X:^ib(1)^p(_LOCK_X)^ro(40x28)^ro(36x24+2)^ro(32x20+2)^p(_UNLOCK_X)
```

### Crop: 300x180+0+0

![reference](./expected/05-position-padding.png)

## Test: 6 Left align

### Args: -ta l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

Used `-ta l`

### Pipe data

Absolute 150px

```
Text^pa(150)Abs150
```

![reference](./expected/06-1-left-abs150.png)

### Pipe data

With `^p(_LEFT)` 

```
SomeText^p(_LEFT)^fg(green)left
```

![reference](./expected/06-2-left-left.png)

### Pipe data

With `^p(_CENTER)`

```
SomeText^p(_CENTER)^fg(green)CENTER
```

![reference](./expected/06-3-left-center.png)

### Pipe data

With `^p(_RIGHT)`

```
SomeText^p(_RIGHT)^fg(green)RIGHT
```

![reference](./expected/06-4-left-right.png)

## Test: 7 Center align

### Args: -ta c -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

Used `-ta c`

### Pipe data

Absolute 150px

```
Text^pa(150)Abs150
```

![reference](./expected/07-1-center-abs150.png)

### Pipe data

With `^p(_LEFT)` 

```
SomeText^p(_LEFT)^fg(green)left
```

![reference](./expected/07-2-center-left.png)

### Pipe data

With `^p(_CENTER)`

```
SomeText^p(_CENTER)^fg(green)CENTER
```

![reference](./expected/07-3-center-center.png)

### Pipe data

With `^p(_RIGHT)`

```
SomeText^p(_RIGHT)^fg(green)RIGHT
```

![reference](./expected/07-4-center-right.png)

## Test: 8 Right align

### Args: -ta r -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

Used `-ta r`

### Pipe data

Absolute 150px

```
Text^pa(150)Abs150
```

![reference](./expected/08-1-right-abs150.png)

### Pipe data

With `^p(_LEFT)` 

```
SomeText^p(_LEFT)^fg(green)left
```

![reference](./expected/08-2-right-left.png)

### Pipe data

With `^p(_CENTER)`

```
SomeText^p(_CENTER)^fg(green)CENTER
```

![reference](./expected/08-3-right-center.png)

### Pipe data

With `^p(_RIGHT)`

```
SomeText^p(_RIGHT)^fg(green)RIGHT
```

![reference](./expected/08-4-right-right.png)

## Test: 9 Block area

Checks text alignment inside fixed-width block areas, including blocks that
contain another formatting command.

### Args: -l 5 -e onstart=uncollapse -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'


### Pipe data

Block area `^ba` support only plain text align, broken ba means there is some other command.

```

Lef      :^ib(1)^ro(50x28)^p(-50)^ba(50,_LEFT)L
Center   :^ib(1)^ro(50x28)^p(-50)^ba(50,_CENTER)C
Right    :^ib(1)^ro(50x28)^p(-50)^ba(50,_RIGHT)R
Broken ba:^ib(1)^ro(50x28)^p(-50)^ba(50,_CENTER)^fg(green)C^ba()
Broken ba:^ib(1)^ro(50x28)^p(-50)^ba(50,_RIGHT)^fg(green)R^ba()
```

### Crop: 300x180+0+0

![reference](./expected/09-block-area.png)

## Test: 10 Click Area

Checks the boundaries of two adjacent clickable areas.

### Args: -ta l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'


### Pipe data

2 Sensetive Areas.

Area1:
      
      x1=0, x2=99
      y1= 7, y2=23

Because font is Y centered, `(30 - 16) / 2 = 7px` offset from top&bottom.

Area2:
 
      x1=100, x2=199

```
^ca(1, printf "area1")^bg(#050)^ba(100,_CENTER)area1^ca()^ca(1, printf "area2")^bg(#550)^ba(100,_CENTER)area2^ca()
```

### Mouse: 99,6

### Click and check output: 1,

No area, 1px Y before font start

### Mouse: 99,7

### Click and check output: 1, area1 

Area1

### Mouse: 99,23

### Click and check output: 1, area1 

Area1

### Mouse: 99,24

### Click and check output: 1, 

No Area, +1px after font height

### Mouse: 100,23

### Click and check output: 1, area2 

Area2

### Mouse: 199,23

### Click and check output: 1, area2 

Area2, last bottom pixel of area

### Mouse: 200,23

### Click and check output: 1, 

No area, +1px X after area2

## Test: 11 Icons

### Args: -fn "DejaVu Sans Mono:size=10:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data


```
^fg(green)^i(bitmaps/envelope.xbm)^i(./bitmaps/battery_on.xpm)
```

![reference](./expected/11-icons.png)

### Pipe data

Multiple background of icons

```
^fg(black)^bg(red)b/r^i(bitmaps/envelope.xbm)^i(bitmaps/battery_on.xpm)  ^fg(red)^bg(blue)r/b^i(bitmaps/envelope.xbm)^i(bitmaps/battery_on.xpm) ^fg(black)^bg(pink)b/p^i(bitmaps/envelope.xbm)^i(bitmaps/battery_on.xpm)
```

![reference](./expected/11-icons-2-backgrounds.png)


## Test: 12 Action: 'menuprint'

Checks that `menuprint` returns the selected menu row.

### Args: -e 'button1=menuprint;onstart=uncollapse' -m -l 4 -ta l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Mouse: 1, 61

Mouse over second the item (2 * 30 + 1)

### Pipe data

Items for menu, first line is invisible header

```
header
line 1
line 2
line 3
line 4
```

### Click and check output: 1, line 2

### Mouse: 10, 91

### Click and check output: 1, line 3

### Mouse: 10, 121

### Click and check output: 1, line 4

## Test: 13 expand left

Checks leftward resizing as content width changes and when X locking is used.

### Args: -expand left -x 0 -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -bg '#000' -fg '#fff'

### Pipe data

Firstly, draw large text, then short text. 

Expected: the window size is enough to fit the last text.  

```
123456789
123^r(20x10)
```

It is possible to test window alignment in screen space when running in a GitHub
Action environment  (by using  screen crop), but  I want to  able run  this test
locally.

![reference](./expected/13-01-expand-left.png)

### Pipe data

Lock X with expand

```
^p(_LOCK_X)LOCK_X^p(_UNLOCK_X)1234
```

![reference](./expected/13-02-expand-left.png)

## Test: 14 expand right

Checks rightward resizing as content width changes and when X locking is used.

### Args: -expand right -x 0 -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -bg '#000' -fg '#fff'

### Pipe data

```
123456789
123^r(20x10)
```

![reference](./expected/14-01-expand-left.png)

### Pipe data

Lock X with expand

```
^p(_LOCK_X)LOCK_X^p(_UNLOCK_X)1234
```

![reference](./expected/14-02-expand-left.png)

## Test: 15 Align commands

Checks mixed left, center, and right alignment commands across several lines.

### Args: -l 5 -e onstart=uncollapse -fn "DejaVu Sans Mono:size=10:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 400 -bg '#000' -fg '#fff'

### Pipe data

Use different aligns (`^left()` and so on). Should reset settings

```
^left()^fg(red)1 | 2 | 3 | ^center()^fg(blue)12:34 ^right()^fg(darkgreen) CPU ^fg(green)1% ^fg(darkgreen)Mem: ^fg(green)99%
^left()^fg(red)1 Left ^right()^fg(green)2 Right ^center()^fg(blue)3 Center
^left()^fg(red)Left only
^right()^fg(green)Right only
^center()^fg(blue)Center only
^right()^fg(green)^r(350x20)Right^left()Left^r(20x10)
```

### Crop: 400x180+0+0

![reference](./expected/15-align-commands.png)


## Test: 16 normbg/normfg commands

Checks runtime changes to the default colors and font after menu contents are
replaced.

### Args: -l 5 -e onstart=uncollapse -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg pink

### Pipe data

`^normfg` and `^normbg` used for changing fg and bg. You should use `^tw()` and `^cs()` to clear all

```
^normfg(yellow)
^normbg(red)
^tw()Head
^cs()
Line 1
Line 2
```

### Crop: 300x180+0+0

![reference](./expected/16-norm-1.png)

### Pipe data

`^normfn` is used for changing default font. You should use `^tw()` and `^cs()` to clear all

```
^normfn(DejaVu Sans Mono:size=8:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none)
^tw()Head
^cs()
Line 1
Line 2
```

### Crop: 300x180+0+0

![reference](./expected/16-norm-2-font.png)

## Test: 17 Delayed persist `-p 2`

This test run in persist 2 second mode. App must exit after 1 second

### Args: -h 30 -w 300 -p 2

### Mouse: 400,10

Ensure the mouse is not over the window.

### Sleep: 1

Sleep for 1 second, and check if still running

### Dzen app is running?: yes

### Sleep: 2

### Dzen app is running?: no

## Test: 18 Tooltip behavior `-p 1`

This test runs in persist mode for 1 second. The app must exit after 1 second,
but only if the mouse is not over the window.

### Args: -h 30 -w 300 -p 1

Use `-p 1`, delay for 1 seconds

### Mouse: 10,10

Move mouse over window

### Sleep: 2

### Dzen app is running?: yes

The app must still be running.

### Mouse: 400,10

Move mouse somewhere outside the dzen2 window

### Sleep: 2

### Dzen app is running?: no

## Test: 19 Scroll home before input

`scrollhome` from `onstart` must keep the slave window at the beginning when
input arrives after startup.

### Args: -l 5 -e 'onstart=uncollapse,scrollhome,grabkeys;key_Down=scrolldown' -ta l -sa l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data

```
Header
Line 1
Line 2
Line 3
Line 4
Line 5
Line 6
Line 7
Line 8
```

### Crop: 300x180+0+0

![reference](./expected/19-scrollhome-onstart.png)

### Press key: Down

The slave window must scroll down by one line.

![reference](./expected/19-scrollhome-key-down.png)

## Test: 20 Escaped command marker

Doubling `^` must render one literal command marker without parsing the text
that follows it as an in-text command.

### Args: -l 1 -e onstart=uncollapse -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data

```
Esc: ^^fg(red) literal
^^^^ -> ^^ | ^fg(red)red
```

### Crop: 300x60+0+0

![reference](./expected/20-escaped-command-marker.png)

## Test: 21 Underline and overline

Decorations cover text, icons, graphics, relative and absolute positioning,
including drawing while horizontal advancement is locked. The first line also
checks staggered overlap, active style replacement, an empty span, and an
invalid command that must leave the active overline unchanged.

### Args: -l 2 -e onstart=uncollapse -ta l -sa l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 400 -bg '#000' -fg '#fff' -underline 3,#ff5555 -overline 2,#50fa7b

### Pipe data

```
^underline()Under^underline(off) ^overline()Over^overline(off) ^underline(2,#5fafff)^overline(3,#ffff00)Both^overline(off)^underline(off) ^underline()U^overline()B^underline(off)O^overline(off) ^underline(2,#5fafff)A^underline(4,#ff79c6)B^underline(off) ^overline()^overline(off)^overline()X^overline(off )Y^overline(off)
^underline()^i(bitmaps/envelope.xbm)^p(4)^r(20x12)^p(4)^ro(20x12)^p(4)^c(10)^p(4)^co(10)^underline(off)
^overline()A^p(15)^p(_LOCK_X)^ro(30x20)^p(_UNLOCK_X)^p(35)^pa(120)^r(12x8)^overline(off)
```

### Crop: 400x90+0+0

![reference](./expected/21-underline-overline.png)

## Test: 22 Decoration Xresources and CLI precedence

The overline uses its X resource, while the underline command-line option
overrides its X resource.

### Xresource: dzen2.underline: 5,#ff5555
### Xresource: dzen2.overline: 4,#50fa7b

### Args: -ta l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff' -underline 2,#5fafff

### Pipe data

```
^underline()CLI underline^underline(off) ^overline()resource overline^overline(off)
```

![reference](./expected/22-decoration-xresources.png)

## Test: 23 Decoration menu highlight

Default decoration colors follow the effective foreground when a menu row is
highlighted in reverse mode.

### Args: -m -l 2 -e onstart=uncollapse -ta l -sa l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff' -underline 3 -overline 2

### Pipe data

```
Header
^underline()default underline^underline(off)
^overline()default overline^overline(off)
```

### Crop: 300x90+0+0

![reference](./expected/23-decoration-menu-1.png)

### Mouse: 10,40

![reference](./expected/23-decoration-menu-2-highlight.png)

## Test: 24 Decoration alignment with absolute positioning

Each alignment block underlines ordinary text, the horizontal interval crossed
by `^pa(50)`, and the text drawn at that absolute position.

### Args: -ta l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 400 -bg '#000' -fg '#fff' -underline 3,#ffb52a

### Pipe data

```
^left()^underline()L^pa(50)LPA^underline(off)^center()^underline()C^pa(50)CPA^underline(off)^right()^underline()R^pa(50)RPA^underline(off)
```

### Crop: 400x30+0+0

![reference](./expected/24-decoration-align-absolute.png)

## Test: 25 Vertical-only positioning

`^p(;Y)` and `^pa(;Y)` change Y and leave X alone. The first pair of lines must
look like the second one, which spells out the unchanged X.

### Args: -l 3 -e onstart=uncollapse -ta l -sa l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data

```
^fg(red)^p(_TOP)^p(;3)^r(20x6)^p(;14)^r(20x6)^p(;-14)^r(20x6)^pa(;20)^r(20x6)
^fg(red)^p(_TOP)^p(0;3)^r(20x6)^p(0;14)^r(20x6)^p(0;-14)^r(20x6)^pa(62;20)^r(20x6)
^fg(green)^p(_TOP)^p(;6)A^p(;-6)B
^fg(green)^p(_TOP)^p(0;6)A^p(0;-6)B
```

![reference](./expected/25-vertical-position.png)

## Test: 26 Preloaded fonts keep the normal font

`-fn-preload` must not replace the font selected by `-fn`.

### Args: -ta l -fn-preload "DejaVu Sans Mono:size=8:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data

```
Normal ^fn(0)small^fn() normal
```

![reference](./expected/26-preload-normal-font.png)

## Test: 27 Unknown text color

Text with an unknown color name stays visible in the normal foreground.

### Args: -ta l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data

```
^fg(#0f0)abc^fg(nosuchcolor)def^fg()ghi
```

![reference](./expected/27-unknown-color.png)

## Test: 28 Clear after scrolling

After `^cs()` the slave window follows new input again, even if it had been
scrolled up before.

### Args: -l 3 -e 'onstart=uncollapse,grabkeys;key_Up=scrollup' -ta l -sa l -fn "DejaVu Sans Mono:size=16:dpi=96:spacing=100:style=Book:antialias=true:hinting=false:rgba=none" -h 30 -w 300 -bg '#000' -fg '#fff'

### Pipe data

```
header
old 1
old 2
old 3
old 4
old 5
```

### Press key: Up

![reference](./expected/28-clear-1-scrolled.png)

### Pipe data

```
^cs()
new 1
new 2
new 3
new 4
new 5
```

![reference](./expected/28-clear-2-follows.png)
