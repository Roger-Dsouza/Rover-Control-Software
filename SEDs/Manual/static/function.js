console.log("Hello World.");
let i=1;
snap=document.getElementById("take_image");
snap.addEventListener('click',async ()=>{
    const timeStamp='static-frame?t=${new Date().getTime()}'; //Unique imaage identifier by attaching time.
    const response=await fetch("/static-frame");
    const uniqueURL= await response.blob().then((data)=> {
        const earl=URL.createObjectURL(data);
        return earl;

    }).then(async (link)=>{
        let urlItem=await fetch(link);
        const get_image=await urlItem.blob().then((data)=>{
            const formData=new FormData();
            formData.append('file',data,`snapshot_${new Date().getTime()}.jpg`)
            return formData;

        });
        return get_image;

        
    }).then((form)=>{
        fetch('/uploads',{
            method:'POST',
            body:form
        })
    });
    
    
    

    


   
    
});

const dialog=document.getElementById('snapshot-dialog');
const modalImg=document.getElementById('modal-img');


function openDialog(src){
    modalImg.src=src;
    dialog.showModal();
}

dialog.addEventListener('close',()=>{
    modalImg.src='';
});