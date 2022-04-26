blocky
====

## ffmpeg useful commands

```
ffmpeg -i in.mp4 -vframes 300 "%d.png"
```

```
ffmpeg -r 30 -i "%d.png" -vcodec libx264 -pix_fmt yuv420p out.mp4
```
