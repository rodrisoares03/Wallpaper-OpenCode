import { readFile, stat, writeFile } from "node:fs/promises"
import { existsSync } from "node:fs"
import { join } from "node:path"
import type { Plugin } from "@opencode/plugin/gui"
import { Wallpaper } from "./contract"

// NÃO usar `process` nem `os.homedir()` no topo do módulo:
// o bundle é avaliado também no renderer, onde esses objetos não existem.
const MIME: Record<string, string> = {
  ".png": "image/png",
  ".jpg": "image/jpeg",
  ".jpeg": "image/jpeg",
  ".webp": "image/webp",
  ".gif": "image/gif",
  ".bmp": "image/bmp",
  ".avif": "image/avif",
}

const toDataUrl = async (path: string) => {
  const bytes = await readFile(path)
  const mime = MIME[extnameOf(path)] ?? "application/octet-stream"
  return `data:${mime};base64,${bytes.toString("base64")}`
}

function extnameOf(path: string): string {
  const i = path.lastIndexOf(".")
  return i < 0 ? "" : path.slice(i).toLowerCase()
}

function resolveStateFile(): string {
  // `__dirname` existe no processo principal do Electron.
  if (typeof __dirname === "string") {
    const here = join(__dirname, "..", "wallpaper.txt")
    if (existsSync(here)) return here
  }
  // Fallback para a instalação local conhecida.
  return "D:/Programar/opencode-wallpaper/wallpaper.txt"
}

export const main: Plugin.MainSetup = (ctx) => {
  const PATH_FILE = resolveStateFile()

  ctx.provide(Wallpaper, {
    read: (path) => toDataUrl(path),
    current: async () => {
      try {
        const path = (await readFile(PATH_FILE, "utf8")).replace(/^\uFEFF/, "").trim()
        if (!path) return ""
        const info = await stat(path)
        return `${path}|${info.mtimeMs}`
      } catch {
        return ""
      }
    },
    save: async (path) => {
      await writeFile(PATH_FILE, path, "utf8")
    },
  })
}
