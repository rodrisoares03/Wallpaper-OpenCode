import { createSignal } from "solid-js"
import { Schema } from "effect"
import { Command, Plugin, Store, Style } from "@opencode/plugin/gui"
import { Wallpaper } from "./contract"
import { main } from "./main"

const definition = Plugin.define({
  stores: {
    image: Store.global(Schema.String, ""),
  },
  i18n: {
    en: {
      "command.choose": "Choose background image",
      "command.clear": "Remove background image",
      "command.group": "Appearance",
    },
    pt: {
      "command.choose": "Escolher imagem de fundo",
      "command.clear": "Remover imagem de fundo",
      "command.group": "Aparência",
    },
    "pt-BR": {
      "command.choose": "Escolher imagem de fundo",
      "command.clear": "Remover imagem de fundo",
      "command.group": "Aparência",
    },
  },
})

export default Plugin.define({
  ...definition,
  main,
  setup(ctx) {
    const [dataUrl, setDataUrl] = createSignal("")
    const [fitMode, setFitMode] = createSignal("cover")

    const apply = async (path: string) => {
      if (!path) {
        ctx.stores.image.set("")
        setDataUrl("")
        await ctx.main(Wallpaper).save("").catch(() => {})
        return
      }

      try {
        const url = await ctx.main(Wallpaper).read(path)
        ctx.stores.image.set(path)
        setDataUrl(url)
        await ctx.main(Wallpaper).save(path).catch(() => {})
      } catch (error) {
        console.error("opencode-wallpaper: could not read image", error)
      }
    }

    const saved = ctx.stores.image.value
    if (saved) void apply(saved)

    // O .exe escreve o caminho em wallpaper.txt; o plugin pega a mudança sozinho.
    let lastKey = ""
    const timer = setInterval(() => {
      void ctx
        .main(Wallpaper)
        .current()
        .then(async (key) => {
          if (key === lastKey) return
          lastKey = key

          if (!key) {
            setDataUrl("")
            return
          }

          const parts = key.split("|")
          const path = parts[0]
          if (!path) return
          if (parts[2]) setFitMode(parts[2])

          try {
            setDataUrl(await ctx.main(Wallpaper).read(path))
          } catch (error) {
            console.error("opencode-wallpaper: could not read image", error)
          }
        })
        .catch(() => {})
    }, 1500)

    ctx.add(Style, () => {
      const url = dataUrl()
      if (!url) return undefined

      const mode = fitMode()
      const size = mode === "contain" ? "contain"
        : mode === "stretch" ? "100% 100%"
        : mode === "center" || mode === "tile" ? "auto"
        : "cover"
      const repeat = mode === "tile" ? "repeat" : "no-repeat"
      const position = mode === "tile" ? "left top" : "center"

      return `
:root, html, body, #root {
  background-color: transparent !important;
  background-image: url("${url}") !important;
  background-size: ${size} !important;
  background-position: ${position} !important;
  background-repeat: ${repeat} !important;
  background-attachment: fixed !important;
}
:root {
  --v2-background-bg-base: rgba(12, 12, 14, 0.45) !important;
  --v2-background-bg-deep: rgba(12, 12, 14, 0.55) !important;
  --v2-background-bg-layer-01: rgba(18, 18, 20, 0.58) !important;
  --v2-background-bg-layer-02: rgba(24, 24, 26, 0.62) !important;
  --v2-background-bg-layer-03: rgba(30, 30, 32, 0.68) !important;
  --v2-background-bg-layer-04: rgba(36, 36, 38, 0.72) !important;
}
`
    })

    ctx.add(Command, () => ({
      id: "choose",
      title: ctx.t("command.choose"),
      group: ctx.t("command.group"),
      run: async () => {
        const [path] =
          (await ctx.desktop?.pick({
            title: ctx.t("command.choose"),
            extensions: ["png", "jpg", "jpeg", "webp", "gif", "bmp", "avif"],
          })) ?? []

        if (path) await apply(path)
      },
    }))

    ctx.add(Command, () => ({
      id: "clear",
      title: ctx.t("command.clear"),
      group: ctx.t("command.group"),
      run: () => void apply(""),
    }))

    return () => clearInterval(timer)
  },
})
