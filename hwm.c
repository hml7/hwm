#include <X11/Xlib.h>
#include <stdlib.h>

#define W		DisplayWidth(d, 0)
#define H		DisplayHeight(d, 0)
#define stk(s)		XKeysymToKeycode(d, XStringToKeysym(s))
#define on(_, ...)	if (e.type == _) { __VA_ARGS__; }
#define map(k, ...)	if (e.xkey.keycode == stk(k)) { __VA_ARGS__; }
#define grab(...)	const char *l[] = { __VA_ARGS__, 0 }; \
					  for (int i = 0; l[i]; i++) XGrabKey(d, stk(l[i]), Mod4Mask, r, 1, 1, 1);

int main() {
	Display *d = XOpenDisplay(0);
	Window r = DefaultRootWindow(d);
	XEvent e;

	Atom ws = XInternAtom(d, "_NET_WM_STATE", 0);
	Atom fs = XInternAtom(d, "_NET_WM_STATE_FULLSCREEN", 0);
	Atom sup[] = { ws, fs };

	XSelectInput(d, r, SubstructureRedirectMask);
	XChangeProperty(d, r, XInternAtom(d, "_NET_SUPPORTED", 0), 4, 32,
			PropModeReplace, (unsigned char *)sup, 2);
	grab("Tab", "q", "e", "x", "Return");

	while (!XNextEvent (d, &e)) {
		on(ConfigureRequest, 
				XMoveResizeWindow(d, e.xconfigure.window, 0, 0, W, H));

		on(MapRequest, 
				XMoveResizeWindow(d, e.xmaprequest.window, 0, 0, W, H);
				XMapWindow(d, e.xmaprequest.window);
				XSetInputFocus(d, e.xmaprequest.window, 2, 0));

		on(ClientMessage,
				if (e.xclient.message_type == ws && e.xclient.data.l[1] == fs) {
				if (e.xclient.data.l[0])
				XChangeProperty(d, e.xclient.window, ws, 4, 32,
						PropModeReplace, (unsigned char *)&fs, 1);
				else
				XDeleteProperty(d, e.xclient.window, ws);
				})

		on(KeyPress, 
				map("Tab", Window rt, pr, *c = 0; unsigned n = 0;
					XCirculateSubwindowsUp(d, r);
					XQueryTree(d, r, &rt, &pr, &c, &n);
					if (n) XSetInputFocus(d, c[n - 1], 2, 0);
					if (c) XFree(c))
				map("q", XKillClient(d, e.xkey.subwindow))
				map("e", system("dmenu_run &"));
				map("x", exit(0));
				map("Return", system("kitty &")));
	}
}
