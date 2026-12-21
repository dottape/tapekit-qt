# TapeKit for Qt

[Unstream](https://unstream.app/) developed and maintains this library for [DotTape](https://dottape.dev/). It works independently of the Unstream player.

Import local [DotTape](https://dottape.dev/) files from a C++17 application on Windows or Linux. This header-only Qt 6.8 Core adapter runs the [TapeKit JS 0.1.3 reader](https://github.com/dottape/tapekit-js/tree/0.1.3) in an offline child process. Supply Node 26 LTS and the complete reader source tree. No browser, web server, account or network request is involved.

## Try it

With Qt available to CMake, Node 26 LTS on PATH and your own local file, run the following in a POSIX shell.

```sh
git clone --branch 0.1.3 https://github.com/dottape/tapekit-js.git
cmake -S . -B build
cmake --build build --config Release
./build/inspect-tape "$(command -v node)" tapekit-js/src/import.mjs /path/to/recording.tape
```

On Windows use the Release executable and absolute paths to node.exe, import.mjs and your tape. The example blocks on the command line. In a GUI, use the asynchronous process signals instead.

## Embed

Use `add_subdirectory` and link `TapeKitQt`. Give each `TapeKit::Import` a writable private parent directory. Connect `process()->finished` and `process()->errorOccurred` before calling `start(runtime, reader, source)`. Supply trusted absolute paths to the runtime and reader. Keep the task alive until the process finishes. Use a queued connection if you destroy the task in the callback.

A false start result or an empty `result()` indicates failure. On success the JSON object contains the edition id, title, publisher, per-side capacity in milliseconds, sides, codec and artwork pages. Numbered files in `directory()` contain the media. An empty audio filename represents silence. Move the folder into your own storage before destroying the task to retain it. Destruction cancels pending work and removes temporary files.

The reader’s size, profile, local playback and verification limits apply. The adapter does not decode media, establish identity or grant rights to recordings. Verify codec support separately. Distributing Node and Qt entails their own licensing obligations.

## License

[Apache License 2.0](LICENSE)
