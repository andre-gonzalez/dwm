/* Show a client that asks for attention (_NET_ACTIVE_WINDOW) on the current tag,
 * above the other windows. It does not get the keyboard: a key that the user
 * presses at this moment must not answer a question in that window. */
void
showonrequest(Client *c)
{
	XEvent ev;
	Client *sel = selmon->sel;
	Monitor *old = c->mon;

	if (old != selmon) {
		detach(c);
		detachstack(c);
		c->mon = selmon;
		attach(c);
		attachstack(c);
		if (sel) {
			/* the selected client stays on top of the focus stack */
			detachstack(sel);
			attachstack(sel);
			selmon->sel = sel;
		}
		arrange(old);
	}
	if (old != selmon || !ISVISIBLE(c)) {
		c->tags = selmon->tagset[selmon->seltags];
		c->x = selmon->wx + (selmon->ww - WIDTH(c)) / 2;
		c->y = selmon->wy + (selmon->wh - HEIGHT(c)) / 2;
	}

	if (sel)
		seturgent(c, 1);
	else
		focus(c);
	arrange(selmon);
	XRaiseWindow(dpy, c->win);
	/* the window can appear under the pointer: that must not focus it */
	XSync(dpy, False);
	while (XCheckMaskEvent(dpy, EnterWindowMask, &ev));
}
