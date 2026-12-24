# App Utils

Optional shared application utilities. Apps compose these with other product policies.
With Emulator Machine present, app-utils-snapshot connects synchronous state streams to Storage. Products decide when to save or load. The first nonempty write truncates the destination. A later failure may leave a partial file.
