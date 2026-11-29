import { Schema } from "effect"
import { Ipc } from "@opencode/plugin/gui"

// O id do plugin é o "name" do package.json: opencode-wallpaper.
// Tokens de Ipc precisam começar com esse id.
export const Wallpaper = Ipc.define({
  id: "opencode-wallpaper.file",
  methods: {
    read: {
      input: Schema.String,
      output: Schema.String,
    },
    current: {
      output: Schema.String,
    },
    save: {
      input: Schema.String,
    },
  },
})
