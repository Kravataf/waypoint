#include <stdio.h>
#include <wayland-server-core.h>
#include <wlr/backend.h>
#include <wlr/util/log.h>
#include <wlr/render/wlr_renderer.h>
#include <wlr/render/allocator.h>

// For the basic setup of the compositor I'll most likely keep using tinywl as the main point of reference. 
// But for the actual behaviour, a spatial canvas-styled compositor (driftwm, halley, hevel, ...) could be better..?

struct waypoint_server
{
	struct wl_display *wl_display;
	struct wlr_backend *backend;
	struct wlr_renderer *renderer;
	struct wlr_allocator *allocator;
};

int main(void)
{
	wlr_log_init(WLR_DEBUG, NULL);

	struct waypoint_server server = {0};

	server.wl_display = wl_display_create();

	// Abstracts I/O, autocreate picks most suitable backend based on the current env
	server.backend = wlr_backend_autocreate(wl_display_get_event_loop(server.wl_display), NULL);
	if (server.backend == NULL)
	{
		wlr_log(WLR_ERROR, "failed to create wlr_backend");
		return 1;
	}
	wlr_log(WLR_INFO, "wlr_backend created");

	// Abstracts the graphics APIs
	server.renderer = wlr_renderer_autocreate(server.backend);
	if (server.renderer == NULL)
	{
		wlr_log(WLR_ERROR, "failed to create wlr_renderer");
		return 1;
	}
	wlr_log(WLR_INFO, "wlr_renderer created");

	wlr_renderer_init_wl_display(server.renderer, server.wl_display);

	// The bridge between the renderer and backend, allowing wlroots to render on the screen
	server.allocator = wlr_allocator_autocreate(server.backend, server.renderer);
	if (server.allocator == NULL)
	{
		wlr_log(WLR_ERROR, "failed to create wlr_allocator");
		return 1;
	}
	wlr_log(WLR_INFO, "wlr_allocator created");

	wlr_allocator_destroy(server.allocator);
	wlr_renderer_destroy(server.renderer);
	wlr_backend_destroy(server.backend);
	wl_display_destroy(server.wl_display);
	return 0;
}
