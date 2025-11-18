/* GStreamer RTSP Server as a callable function
 * Hardcoded pipeline for USB webcam streaming MJPEG 1080p30 to H.264
 *
 * Compile with:
 * gcc test-launch.c -o test-launch $(pkg-config --cflags --libs gstreamer-rtsp-server-1.0 gstreamer-1.0)
 */

#include <gst/gst.h>
#include <gst/rtsp-server/rtsp-server.h>
#include <stdio.h>

#define DEFAULT_RTSP_PORT "8554"
#define DEFAULT_DISABLE_RTCP FALSE

/* Hardcoded pipeline */
#define CAMERA_PIPELINE "( v4l2src device=/dev/video0 ! image/jpeg, width=1920, height=1080, framerate=30/1 ! jpegdec ! videoconvert ! x264enc tune=zerolatency speed-preset=superfast bitrate=10000 key-int-max=30 ! rtph264pay name=pay0 pt=96 )"

/* ----------------- RTSP SERVER FUNCTION ----------------- */
void start_rtsp_server() {
    /* Initialize GStreamer without command-line arguments */
    gst_init(NULL, NULL);

    char *port = (char *) DEFAULT_RTSP_PORT;
    gboolean disable_rtcp = DEFAULT_DISABLE_RTCP;

    GMainLoop *loop = g_main_loop_new(NULL, FALSE);

    /* Create RTSP server */
    GstRTSPServer *server = gst_rtsp_server_new();
    g_object_set(server, "service", port, NULL);

    /* Get mount points for server */
    GstRTSPMountPoints *mounts = gst_rtsp_server_get_mount_points(server);

    /* Create a media factory for the webcam stream */
    GstRTSPMediaFactory *factory = gst_rtsp_media_factory_new();
    gst_rtsp_media_factory_set_launch(factory, CAMERA_PIPELINE);
    gst_rtsp_media_factory_set_shared(factory, TRUE);
    gst_rtsp_media_factory_set_enable_rtcp(factory, !disable_rtcp);

    /* Attach the factory to /test */
    gst_rtsp_mount_points_add_factory(mounts, "/test", factory);

    g_object_unref(mounts);

    /* Attach server to default main context */
    gst_rtsp_server_attach(server, NULL);

    g_print("RTSP stream ready at rtsp://127.0.0.1:%s/test\n", port);

    g_main_loop_run(loop);
}

int main() {
    start_rtsp_server();
    return 0;
}


