using System;
using System.IO;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Windows.Forms;
using System.Linq;
using System.Collections.Generic;
using System.Xml.Linq;
using System.Xml;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Globalization;

partial class School {
    // New players can leave without writing a partial profile.
    static readonly Dictionary<string,XDocument> draft = new Dictionary<string,XDocument>();
    static bool staging;
    bool inSetup, firstDrive;
    const string completed = "school-setup.txt";

    // A returning player can predate the launcher or use the direct game executable.
    // Treat existing settings as evidence of prior use even without a setup marker.
    static bool NewPlayer() {
        if(File.Exists(config(completed))) return false;
        // A previous game may have generated preferences without ever using the launcher.
        return !new[]{"graph.xml","school-controls.xml","school-scores.xml","screen.xml"}
            .Any(name=>File.Exists(config(name)));
    }

    void OpenHome() {
        firstDrive=NewPlayer();
        staging=firstDrive;
        if(firstDrive) Setup();
        else Home();
    }

    void ReturnToMenu() {
        if(inSetup) Setup();
        else Home();
    }

    void CompleteSetup() {
        if(firstDrive) {
            if(!draft.ContainsKey("school-controls.xml"))
                draft["school-controls.xml"]=LoadDoc("school-controls.xml");
            if(!draft.ContainsKey("graph.xml"))
                draft["graph.xml"]=LoadDoc("graph.xml");
            staging=false;
            try {
                foreach(var pair in draft) SaveDoc(pair.Key,pair.Value);
                Write(completed,"1");
                draft.Clear();
            } catch {
                staging=true;
                throw;
            }
        }
        firstDrive=false;
        inSetup=false;
        Home();
    }

    void ResetProgress() {
        if(Process.GetProcessesByName("speed-dreams-2").Length!=0)
            throw new IOException("Close the game before resetting progress.");
        string file=config("school-scores.xml");
        if(!File.Exists(file)) {
            MessageBox.Show(this,"The skills tree is already empty.","Drift School");
            return;
        }
        if(MessageBox.Show(this,"Start the skills tree over for everyone using this copy? All checkmarks, streaks and stickers will be cleared. Controls, settings and recordings will stay. A backup will be kept.",
            "Reset skills tree",MessageBoxButtons.YesNo,MessageBoxIcon.Question,MessageBoxDefaultButton.Button2)!=DialogResult.Yes) return;
        File.Move(file,file+"."+Guid.NewGuid().ToString("N")+".backup");
        MessageBox.Show(this,"The next drive will start with an empty skills tree.","Drift School");
    }

    void Setup() {
        inSetup=true;
        Page(firstDrive?"First drive":"Options");
        var screen=Screen.FromControl(this);
        var size=screen.Bounds.Size;
        L(firstDrive?"CHECK YOUR CONTROLS":"SCHOOL SETTINGS",32,92,960,55,36,Color.White).Font=face(36,FontStyle.Bold|FontStyle.Italic);
        L(size.Width+" × "+size.Height+"   /   "+(firstDrive?"Window with borders, maximized   /   Chase camera":"Your saved settings are kept"),34,159,950,45,21,sky);
        L(DeviceSummary(),34,206,950,57,19,Color.White).AutoEllipsis=true;
        B("01    Test and map controls",33,290,350,ControlsPage,53);
        L("Check the steering and pedals. Try two buttons together.",412,289,573,55,17,Color.Silver);
        B("02    Display and graphics",33,359,350,()=>Options(false),53);
        L("Select a display mode or keep the recommended settings.",412,360,573,50,17,Color.Silver);
        B("03    Sound",33,428,350,()=>Options(true),53);
        L("Adjust the volume before driving.",412,429,573,50,17,Color.Silver);
        if(!firstDrive) {
            B("Reset skills tree",33,510,350,ResetProgress);
            B("About / Our mission",412,510,350,()=>MessageBox.Show(this,
                "The purpose of Drift School is to develop intentional, repeatable control of a vehicle in oversteer.\n\n"+
                "Students should learn to initiate a drift at will, maintain it, manipulate it and exit it deliberately. They should understand the four parts of a drift sufficiently to recognize their own mistakes and progressively become capable of correcting them independently.\n\n"+
                "Drift angle is a variable available to the driver. Its appropriate use depends on the vehicle, course, momentum and intended outcome.",
                "SpeedHero Drift School / Our mission"));
        }
        else L("Your choices are saved when you continue. You can change them later in Options.",33,515,950,46,18,mint);
        B(firstDrive?"Continue":"Done",730,594,254,CompleteSetup,48).ForeColor=mint;
        FinishPage();
    }
}
