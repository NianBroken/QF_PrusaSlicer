file(GLOB _webview_loaders
    "${WX_BUILD_DIR}/libs/webview/packages/Microsoft.Web.WebView2.*/build/native/${WX_EDGE_ARCH}/WebView2LoaderStatic.lib")
list(LENGTH _webview_loaders _webview_loader_count)
if (NOT _webview_loader_count EQUAL 1)
    message(FATAL_ERROR "Expected one static WebView2 loader for ${WX_EDGE_ARCH}, found ${_webview_loader_count}")
endif ()
file(COPY ${_webview_loaders} DESTINATION "${WX_DEP_LIBDIR}")
