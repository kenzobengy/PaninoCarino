package it.peppe.paninocarino;
import android.app.Activity;
import android.os.Build;
import android.os.Bundle;
import android.view.View;
import android.view.WindowManager;
import android.webkit.*;
import java.io.ByteArrayInputStream;

/** PaninoCarino per Android: la stessa pagina del sito, dentro l'app, senza bisogno di internet. */
public class Gioco extends Activity {
  static final String CASA = "https://paninocarino.app/";
  // mette in pausa; se PaninoCarino sta morendo o rinascendo aspetta che si torni a giocare
  static final String PAUSA = "window.pausa=function(){clearTimeout(window._pt);var s=_x.core_state();if((s&511)===4){if(pulse.indexOf(4)<0)_pcb(4)}else if([3,5,6,12].indexOf(s&255)>=0)window._pt=setTimeout(pausa,60)};";
  WebView w;
  @Override protected void onCreate(Bundle b) {
    super.onCreate(b);
    getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
    if (Build.VERSION.SDK_INT >= 28) { WindowManager.LayoutParams p = getWindow().getAttributes(); p.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES; getWindow().setAttributes(p); }
    w = new WebView(this); w.setBackgroundColor(0xff14083c); w.setOverScrollMode(View.OVER_SCROLL_NEVER); w.setVerticalScrollBarEnabled(false); w.setHorizontalScrollBarEnabled(false);
    WebSettings s = w.getSettings(); s.setJavaScriptEnabled(true); s.setDomStorageEnabled(true); s.setMediaPlaybackRequiresUserGesture(false); s.setTextZoom(100); s.setAllowFileAccess(false); s.setAllowContentAccess(false);
    w.setWebViewClient(new WebViewClient() {
      @Override public WebResourceResponse shouldInterceptRequest(WebView v, WebResourceRequest r) {
        String u = r.getUrl().toString(); int q = u.indexOf('?'); if (q > 0) u = u.substring(0, q);
        try { if (u.equals(CASA)) return new WebResourceResponse("text/html", "utf-8", getAssets().open("index.html")); } catch (Exception e) { }
        return new WebResourceResponse("text/plain", "utf-8", 404, "Non trovato", null, new ByteArrayInputStream(new byte[0]));
      }
      @Override public boolean shouldOverrideUrlLoading(WebView v, WebResourceRequest r) { return true; }
      @Override public boolean onRenderProcessGone(WebView v, RenderProcessGoneDetail d) { recreate(); return true; }
    });
    setContentView(w); schermo(); w.loadUrl(CASA);
  }
  void schermo() { w.setSystemUiVisibility(View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY | View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_LAYOUT_STABLE | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION); }
  @Override public void onWindowFocusChanged(boolean f) { super.onWindowFocusChanged(f); if (f) schermo(); }
  // se arriva una telefonata o si cambia app: gioco in pausa e musica ferma
  @Override protected void onPause() { w.evaluateJavascript(PAUSA + "try{pausa();if(ac)ac.suspend()}catch(e){}", null); w.onPause(); super.onPause(); }
  @Override protected void onResume() { super.onResume(); w.onResume(); w.evaluateJavascript(PAUSA + "try{pausa();if(ac)ac.resume()}catch(e){}", null); }
  @Override protected void onDestroy() { w.destroy(); super.onDestroy(); }
  // tasto indietro: pausa durante il gioco, torna al titolo dalle altre schermate, esce dal titolo
  @Override public void onBackPressed() { w.evaluateJavascript(PAUSA + "(function(){try{var s=_x.core_state()&255;if(s===0)return 1;if(s>=3&&s<=6&&s!==4||s===12)pausa();else _pcb(4);return 0}catch(e){return 1}})()", r -> { if ("1".equals(r)) finish(); }); }
}
