from flask import *
import os
import cv2 as cv
app=Flask(__name__)
cap=cv.VideoCapture(0,cv.CAP_DSHOW)
cap.set(cv.CAP_PROP_FRAME_WIDTH,1280)
cap.set(cv.CAP_PROP_FRAME_HEIGHT,720)
detect=cv.QRCodeDetector()


def top_three_pics():
   target=os.listdir("./static/uploads")
   if len(target)<3:
      return target
   else:
      return [target[0],target[1],target[2]]

shot=0
def frame_render():
    read=0
    global shot
    while True:        
        ret,frame=cap.read()
        if not ret:
            print("Cannot open camera.")
            break
        #*********************************************
        #QR Code Detection Area.
        if read%10==0:
            gray=cv.cvtColor(frame,cv.COLOR_BGR2GRAY)
            contrast=cv.createCLAHE(clipLimit=3.0,tileGridSize=(8,8))
            enhanced_gray=contrast.apply(gray)
           
            found,info,points,straight_qrcode=detect.detectAndDecodeMulti(enhanced_gray)
        # data returns the actual decoded information.
        # bbox returns the matrix corresponding to 4 corners of detected code's box.
        # straight_qrcode: Represents the digitized version of parsed code.
            if found:
                print(info)




        #*********************************************
        success,buffer=cv.imencode('.jpg',frame)
        
        if not success:
            print("Failure Point I")
            break
        frame=buffer.tobytes()
        shot=frame
        yield (b'--frame\r\n'
               b'Content-Type:image/jpeg\r\n\r\n'+frame+b'\r\n')

@app.route("/")
def base():
    return render_template("main.html",list=top_three_pics())        
@app.route('/video_feed')
def video_feed():
    return Response(frame_render(),mimetype='multipart/x-mixed-replace; boundary=frame')
@app.route('/static-frame',methods=['GET'])
def still():
    if request.method=='GET':
     return Response(shot,mimetype="image/jpeg")
    else:
     return Response(shot,mimetype="image/jpeg")

@app.route('/uploads',methods=['GET','POST'])
def upload_file():
   if request.method=='POST':
      f=request.files['file']
      f.save(f'static/uploads/{f.filename}')  
   print("CWD files:",os.listdir("./static/uploads"))
   return render_template("main.html",list=top_three_pics()) 
@app.route('/image/<string:tag>')
def image_view(tag):
   if f"{tag}" in os.listdir("./static/uploads"):
    return send_from_directory('./static/uploads',f'{tag}')
   else:
    return render_template("main.html",list=top_three_pics())
      
@app.route("/images")
def load_images():
   print(os.listdir("./static/uploads"))
   return render_template("images.html",image_links=os.listdir("./static/uploads"))
      
   

        






