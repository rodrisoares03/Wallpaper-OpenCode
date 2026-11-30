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

function resolvePackageDir(): string {
  // `__dirname` existe no processo principal do Electron.
  if (typeof __dirname === "string") {
    const dir = join(__dirname, "..")
    if (existsSync(join(dir, "wallpaper.txt"))) return dir
  }
  // Fallback para a instalação local conhecida.
  return "D:/Programar/opencode-wallpaper"
}

export const main: Plugin.MainSetup = (ctx) => {
  const PACKAGE_DIR = resolvePackageDir()
  const PATH_FILE = join(PACKAGE_DIR, "wallpaper.txt")
  const MODE_FILE = join(PACKAGE_DIR, "wallpaper-mode.txt")

  ctx.provide(Wallpaper, {
    read: (path) => toDataUrl(path),
    current: async () => {
      try {
        const path = (await readFile(PATH_FILE, "utf8")).replace(/^\uFEFF/, "").trim()
        if (!path) return ""
        const info = await stat(path)
        let mode = "cover"
        try {
          const saved = (await readFile(MODE_FILE, "utf8")).replace(/^\uFEFF/, "").trim()
          if (saved) mode = saved
        } catch { }
        return `${path}|${info.mtimeMs}|${mode}`
      } catch {
        return ""
      }
    },
    save: async (path) => {
      await writeFile(PATH_FILE, path, "utf8")
    },
  })
}
