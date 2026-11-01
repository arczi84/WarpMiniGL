# V30 SDK provenance

MiniGLV3D 30.0 (original patches by ladislawv) ships the renderer sources but
not the library's client layer, so this SDK has two parts:

- libraryroot/include/mgl and backend/include: unchanged copies from
  MiniGLV3D 30.0 (gl/include/mgl, backend/include).
- libraryroot/client and libraryroot/include/{clib,libraries,proto}, mgl/minigl.h,
  mgl/mglmacros.h, extra.h: the V29.1 SDK, with MINIGL_VERSION raised to 30.

The 30.0 binary reports dispatch ABI 5 with 214 entries. V29.1 has 204 and
30.0 only appends to them (GLNormal3fv and the buffer object calls, which the
wrapper does not use), so the V29.1 table is a valid prefix.

MiniGL's own copyright and licence notices are retained in the headers.
